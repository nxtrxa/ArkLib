#import "io/arkprint.h"

#import <math.h>
#import <string.h>
#import <wchar.h>

ARK_BEGIN

/* ---- low-level emit helpers --------------------------------------------- */

ARKINTERNAL fault pad (ark_io_sink* _s, char _ch, usz _n) {
	char blk[32];
	memset (blk, _ch, sizeof (blk));
	while (_n) {
		usz k = _n < sizeof (blk) ? _n : sizeof (blk);
		ark_propagate_fault (ark_io_sink_put (_s, blk, k));
		_n -= k;
	}
	return $SUCCESS;
}

ARKINTERNAL u0 split_pad (char _align, char _dflt, usz _w, usz* __noalias__ o_l, usz* __noalias__ o_r) {
	switch (_align ? _align : _dflt) {
		case '<':
			*o_l = 0;
			*o_r = _w;
			break;
		case '^':
			*o_l = _w / 2;
			*o_r = _w - *o_l;
			break;
		default:
			*o_l = _w;
			*o_r = 0;
			break;
	}
}

/* Width counts BYTES (narrow text) — see emit_wide for wide strings. */
ARKINTERNAL fault emit_padded (
	ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, char _dflt, CString __noalias__ _p, usz _n
) {
	usz l, r;
	split_pad (_sp->_align, _dflt, _sp->_width > _n ? _sp->_width - _n : 0, &l, &r);
	char fill = _sp->_fill ? _sp->_fill : ' ';
	ark_propagate_fault (pad (_s, fill, l));
	ark_propagate_fault (ark_io_sink_put (_s, _p, _n));
	return pad (_s, fill, r);
}

ARKINTERNAL fault emit_number (
	ark_io_sink* __noalias__	   _s,
	const ark_io_spec* __noalias__ _sp,
	char						   _sign,
	CString __noalias__			   _prefix,
	CString __noalias__			   _dig,
	usz							   _nd,
	bool						   _zero_ok
) {
	usz sl = _sign != 0, pl = ARK_STRLEN (_prefix), body = sl + pl + _nd;
	usz w = _sp->_width > body ? _sp->_width - body : 0;

	if (_sp->_zero && _zero_ok && !_sp->_align) { /* sign, prefix, zeros, digits */
		if (sl) ark_propagate_fault (ark_io_sink_put (_s, &_sign, 1));
		ark_propagate_fault (ark_io_sink_put (_s, _prefix, pl));
		ark_propagate_fault (pad (_s, '0', w));
		return ark_io_sink_put (_s, _dig, _nd);
	}
	usz l, r;
	split_pad (_sp->_align, '>', w, &l, &r);
	char fill = _sp->_fill ? _sp->_fill : ' ';
	ark_propagate_fault (pad (_s, fill, l));
	if (sl) ark_propagate_fault (ark_io_sink_put (_s, &_sign, 1));
	ark_propagate_fault (ark_io_sink_put (_s, _prefix, pl));
	ark_propagate_fault (ark_io_sink_put (_s, _dig, _nd));
	return pad (_s, fill, r);
}

/*
 * Integer types handlers.
 */

#define normalize(M, B)                                                                                                \
	do {                                                                                                               \
		o_buff[--i]	  = _digs[(u32)((M) & ((1u << (B)) - 1u))];                                                        \
		(M)			>>= (B);                                                                                           \
	} while (M)

/* Fills o_buff from the end; returns the index of the first digit. */
ARKINTERNAL usz fill_digs (char* __noalias__ o_buff, usz _sz, u128 _mag, u32 _base, CString __noalias__ _digs) {
	usz i = _sz;

	if (_mag <= UINT64_MAX) { /* hot path: native 64-bit arithmetic */
		u64 m = (u64)_mag;
		switch (_base) {
			case 10:
				do {
					o_buff[--i]	 = _digs[m % 10];
					m			/= 10;
				} while (m);
				break;
			case 16:
				normalize (m, 4);
				break;
			case 8:
				normalize (m, 3);
				break;
			case 2:
				normalize (m, 1);
				break;
			default:
				ark_pp_if_else (ARKLIB_DEBUG_BUILD, unreachable ();, ARK_TRAP ();)
		}
		return i;
	}

	switch (_base) { /* cold path: value > 2^64 */
		case 16:
			normalize (_mag, 4);
			break;
		case 8:
			normalize (_mag, 3);
			break;
		case 2:
			normalize (_mag, 1);
			break;
		case 10: {
			/* Peel 19-digit chunks: 10^19 fits in u64 and a u128 has at most 39 digits. */
			static constexpr u64 P19 = UINT64_C (10000000000000000000);
			while (_mag > UINT64_MAX) {
				u128 q = _mag / P19;
				u64	 c = (u64)(_mag - q * P19);
				_mag   = q;
				$for (k, (u32)19) { /* interior chunk: zero-padded to 19 digits */
					o_buff[--i]	 = _digs[c % 10];
					c			/= 10;
				}
			}
			u64 m = (u64)_mag; /* leading chunk: no padding */
			do {
				o_buff[--i]	 = _digs[m % 10];
				m			/= 10;
			} while (m);
			break;
		}
		default:
			ark_pp_if_else (ARKLIB_DEBUG_BUILD, unreachable ();, ARK_TRAP ();)
	}
	return i;
}

ARKINTERNAL fault fmt_integer (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, bool _neg, u128 _mag) {
	u32		base   = 10;
	CString prefix = "", digs = "0123456789abcdef";
	switch (_sp->_type) {
		case 'x':
			base = 16;
			if (_sp->_alt) prefix = "0x";
			break;
		case 'X':
			base = 16;
			digs = "0123456789ABCDEF";
			if (_sp->_alt) prefix = "0X";
			break;
		case 'o':
			base = 8;
			if (_sp->_alt) prefix = "0o";
			break;
		case 'b':
			base = 2;
			if (_sp->_alt) prefix = "0b";
			break;
		default:
			break;
	}
	char buff[128]; /* 128 binary digits is the worst case */
	usz	 i	  = fill_digs (buff, sizeof (buff), _mag, base, digs);
	char sign = _neg ? '-' : _sp->_plus ? '+' : 0;
	return emit_number (_s, _sp, sign, prefix, buff + i, sizeof (buff) - i, true);
}

ARKINTERNAL fault fmt_signed_int (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, i128 _x) {
	bool neg = _x < 0;
	return fmt_integer (_s, _sp, neg, neg ? 0 - (u128)_x : (u128)_x);
}

/* The C format string is BUILT here from a validated spec; callers never supply
 * one. Decimal point follows the current C locale. */
ARKINTERNAL fault fmt_float (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, double _x) {
	char f[8];
	usz	 k = 0;
	f[k++] = '%';
	if (_sp->_plus) f[k++] = '+';
	if (_sp->_alt) f[k++] = '#';
	f[k++] = '.';
	f[k++] = '*';
	f[k++] = _sp->_type ? _sp->_type : 'g';
	f[k]   = '\0';

	char out[512]; /* DBL_MAX with %f is 309 digits; prec is capped at 99 */
	i32	 len = snprintf (out, sizeof (out), f, _sp->_prec, _x); /* prec < 0 == omitted */
	if (len < 0 || (usz)len >= sizeof (out)) return ark_fault (ARK_IO_BADFMT);

	char	sign = 0;
	CString d	 = out;
	usz		nd	 = (usz)len;
	if (out[0] == '+' || out[0] == '-') {
		sign = out[0];
		++d;
		--nd;
	}
	return emit_number (_s, _sp, sign, "", d, nd, isfinite (_x));
}

/* ---- narrow strings ---------------------------------------------------------- */

ARKINTERNAL fault
fmt_cstr (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, CString __restrict__ _str) {
	if (!_str) _str = "(null)";
	usz n = 0, cap = _sp->_prec >= 0 ? (usz)_sp->_prec : SIZE_MAX; /* may cut UTF-8 mid-sequence */
	while (n < cap && _str[n])
		++n;
	return emit_padded (_s, _sp, '<', _str, n);
}

ARKINTERNAL fault fmt_strn (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, CString _str, sz _n) {
	if (_n < 0 || (!_str && _n)) return ark_fault (ARK_IO_NULL_DATA);
	if (_sp->_prec >= 0 && _sp->_prec < _n) _n = _sp->_prec;
	return emit_padded (_s, _sp, '<', _str, (usz)_n);
}

/*
 * Wide strings
 *
 * wchar_t is transcoded to UTF-8 explicitly: no locale, no fixed buffer.
 *   - UTF-32 wchar_t (Linux/macOS) and UTF-16 wchar_t (Windows) are both handled.
 *   - Invalid input (lone surrogate, > U+10FFFF) prints U+FFFD instead of failing.
 *   - width and precision count CODE POINTS (the natural unit of a wide string).
 *     They are not display columns.
 */

#define ARK_WC_REPLACEMENT UINT32_C (0xFFFD)

/* Decodes one scalar value; always consumes at least one unit. */
ARKINTERNAL u32 wc_decode (WCString __noalias__ _p, usz _left, usz* __noalias__ o_used) {
	u32 u	= (u32)_p[0]; /* a negative wchar_t becomes > 0x10FFFF and is rejected below */
	*o_used = 1;
#if WCHAR_MAX > 0xFFFFu /* UTF-32 wchar_t */
	(u0) _left;
	if (u > 0x10FFFFu || (u >= 0xD800u && u <= 0xDFFFu)) return ARK_WC_REPLACEMENT;
	return u;
#else  /* UTF-16 wchar_t */
	if (u >= 0xD800u && u <= 0xDBFFu) { /* high surrogate: needs a low one */
		if (_left > 1) {
			u32 lo = (u32)_p[1];
			if (lo >= 0xDC00u && lo <= 0xDFFFu) {
				*o_used = 2;
				return 0x10000u + ((u - 0xD800u) << 10) + (lo - 0xDC00u);
			}
		}
		return ARK_WC_REPLACEMENT;
	}
	if (u >= 0xDC00u && u <= 0xDFFFu) return ARK_WC_REPLACEMENT; /* lone low surrogate */
	return u;
#endif /* WCHAR_MAX > 0xFFFFu */
}

/* _cp must be a valid scalar value (wc_decode guarantees it). Returns bytes written (1-4). */
ARKINTERNAL usz utf8_encode (u32 _cp, char* __noalias__ o_out) {
	if (_cp < 0x80u) {
		o_out[0] = (char)_cp;
		return 1;
	}
	if (_cp < 0x800u) {
		o_out[0] = (char)(0xC0u | (_cp >> 6));
		o_out[1] = (char)(0x80u | (_cp & 0x3Fu));
		return 2;
	}
	if (_cp < 0x10000u) {
		o_out[0] = (char)(0xE0u | (_cp >> 12));
		o_out[1] = (char)(0x80u | ((_cp >> 6) & 0x3Fu));
		o_out[2] = (char)(0x80u | (_cp & 0x3Fu));
		return 3;
	}
	o_out[0] = (char)(0xF0u | (_cp >> 18));
	o_out[1] = (char)(0x80u | ((_cp >> 12) & 0x3Fu));
	o_out[2] = (char)(0x80u | ((_cp >> 6) & 0x3Fu));
	o_out[3] = (char)(0x80u | (_cp & 0x3Fu));
	return 4;
}

/* ZTERM: STR is NUL-terminated and N is ignored; otherwise exactly N units. */
ARKINTERNAL fault emit_wide (
	ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, WCString __noalias__ _str, usz _n, bool _zterm
) {
	usz cap_cp = _sp->_prec >= 0 ? (usz)_sp->_prec : SIZE_MAX;
	usz ncp = 0, nel = 0;

	/* pass 1: how many code points (<= precision), and how many wchar_t units they span */
	while (ncp < cap_cp && (_zterm ? _str[nel] != 0 : nel < _n)) {
		usz used;
		(u0) wc_decode (_str + nel, _zterm ? 2 : _n - nel, &used); /* NUL-terminated: unit [nel+1] is readable */
		nel += used;
		++ncp;
	}

	usz l, r;
	split_pad (_sp->_align, '<', _sp->_width > ncp ? _sp->_width - ncp : 0, &l, &r);
	char fill = _sp->_fill ? _sp->_fill : ' ';
	ark_propagate_fault (pad (_s, fill, l));

	/* pass 2: transcode through a small chunk so the sink sees few, large writes */
	char blk[64];
	usz	 used_blk = 0;
	for (usz at = 0; at < nel;) {
		usz used;
		u32 cp	= wc_decode (_str + at, nel - at, &used);
		at	   += used;
		if (used_blk + 4 > sizeof (blk)) {
			ark_propagate_fault (ark_io_sink_put (_s, blk, used_blk));
			used_blk = 0;
		}
		used_blk += utf8_encode (cp, blk + used_blk);
	}
	ark_propagate_fault (ark_io_sink_put (_s, blk, used_blk));
	return pad (_s, fill, r);
}

ARKINTERNAL fault
fmt_wcstr (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, WCString __restrict__ _wcstr) {
	if (!_wcstr) return fmt_cstr (_s, _sp, "(null)");
	return emit_wide (_s, _sp, _wcstr, 0, true);
}

ARKINTERNAL fault fmt_wstrn (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, WCString _str, sz _n) {
	if (_n < 0 || (!_str && _n)) return ark_fault (ARK_IO_NULL_DATA);
	return emit_wide (_s, _sp, _str, (usz)_n, false);
}

/* ---- spec validation / per-value dispatch ------------------------------------ */

/* Which specs are legal for which type. Checked BEFORE any byte is written. */
ARKINTERNAL bool ckd_spec (const ark_io_spec* __noalias__ _sp, ark_io_expr_tag _t) {
	static CString const allowed[] = {
		[ARK_IO_TT_BOOL]  = "sdxXob",
		[ARK_IO_TT_CHAR]  = "cdxXob",
		[ARK_IO_TT_INT]	  = "dxXob",
		[ARK_IO_TT_UINT]  = "dxXob",
		[ARK_IO_TT_I128]  = "dxXob",
		[ARK_IO_TT_U128]  = "dxXob",
		[ARK_IO_TT_FLOAT] = "fFeEgGaA",
		[ARK_IO_TT_CSTR]  = "s",
		[ARK_IO_TT_WCSTR] = "s",
		[ARK_IO_TT_STRN]  = "s",
		[ARK_IO_TT_WSTRN] = "s",
		[ARK_IO_TT_PTR]	  = "p",
		[ARK_IO_TT_NULL]  = "s",
	};
	const bool text = _t == ARK_IO_TT_CSTR || _t == ARK_IO_TT_STRN || _t == ARK_IO_TT_WCSTR || _t == ARK_IO_TT_WSTRN;

	if (_t == ARK_IO_TT_CUSTOM) return true; /* the callback validates its own spec */
	if (_t < 0 || _t >= (sz)countof (allowed) || !allowed[_t]) return false;
	if (!strchr (allowed[_t], _sp->_type)) return false; /* type 0 matches the NUL: "default" is always allowed */
	if (_sp->_prec >= 0 && _t != ARK_IO_TT_FLOAT && !text) return false;
	if (text && (_sp->_plus || _sp->_zero || _sp->_alt)) return false;
	return true;
}

ARKINTERNAL fault
fmt_expr (ark_io_sink* __noalias__ _s, const ark_io_spec* __noalias__ _sp, const ark_io_expr* __noalias__ _e) {
	if (!ckd_spec (_sp, _e->tag)) return ark_fault (ARK_IO_IVSPEC);
	if (_s->_dry) return $SUCCESS;

	switch (_e->tag) {
		case ARK_IO_TT_BOOL:
			if (_sp->_type == 0 || _sp->_type == 's') {
				CString t = _e->b ? "true" : "false";
				return emit_padded (_s, _sp, '<', t, ARK_STRLEN (t));
			}
			return fmt_integer (_s, _sp, false, _e->b);
		case ARK_IO_TT_CHAR:
			if (_sp->_type == 0 || _sp->_type == 'c') {
				char c = (char)_e->c;
				return emit_padded (_s, _sp, '<', &c, 1);
			}
			return fmt_signed_int (_s, _sp, _e->c);
		case ARK_IO_TT_INT:
			return fmt_signed_int (_s, _sp, _e->i);
		case ARK_IO_TT_UINT:
			return fmt_integer (_s, _sp, false, _e->u);
		case ARK_IO_TT_I128:
			return fmt_signed_int (_s, _sp, _e->lld);
		case ARK_IO_TT_U128:
			return fmt_integer (_s, _sp, false, _e->llu);
		case ARK_IO_TT_FLOAT:
			return fmt_float (_s, _sp, _e->f);
		case ARK_IO_TT_CSTR:
			return fmt_cstr (_s, _sp, _e->cs);
		case ARK_IO_TT_WCSTR:
			return fmt_wcstr (_s, _sp, _e->wcs);
		case ARK_IO_TT_STRN:
			return fmt_strn (_s, _sp, _e->sn.data, _e->sn.len);
		case ARK_IO_TT_WSTRN:
			return fmt_wstrn (_s, _sp, _e->wsn.data, _e->wsn.len);
		case ARK_IO_TT_NULL:
			return fmt_cstr (_s, _sp, "nullptr");
		case ARK_IO_TT_PTR: {
			ark_io_spec q = *_sp;
			q._type		  = 'x';
			q._alt		  = true;
			return fmt_integer (_s, &q, false, (uintptr_t)_e->p);
		}
		case ARK_IO_TT_CUSTOM:
			return _e->g.printer (_s, _sp, _e->g._obj);
		case ARK_IO_TT_SENTINEL:
			break;
	}
	return ark_fault (ARK_IO_IVSPEC, "no match");
}

/* ---- format string -------------------------------------------------------------- */

#define is_align(C) ((C) == '<' || (C) == '>' || (C) == '^')

/* _p points just after ':'. Returns the pointer just after '}' or nullptr. */
ARKINTERNAL Char* parse_spec (CString __noalias__ _p, ark_io_spec* __noalias__ o_sp) {
	*o_sp = (ark_io_spec) {._prec = -1};

	if (_p[0] && _p[0] != '}' && is_align (_p[1])) {
		o_sp->_fill	  = _p[0];
		o_sp->_align  = _p[1];
		_p			 += 2;
	} else if (is_align (_p[0])) {
		o_sp->_align = _p[0];
		++_p;
	}

	for (;; ++_p) {
		switch (*_p) {
			case '+':
				o_sp->_plus = true;
				continue;
			case '#':
				o_sp->_alt = true;
				continue;
			case '0':
				o_sp->_zero = true;
				continue;
			default:
				break;
		}
		break;
	}
	while (*_p >= '0' && *_p <= '9') {
		o_sp->_width = o_sp->_width * 10 + (u32)(*_p++ - '0');
		if (o_sp->_width > ARK_IO_PRINT_MAX_FIELD) return nullptr;
	}
	if (*_p == '.') {
		++_p;
		if (!(*_p >= '0' && *_p <= '9')) return nullptr;
		o_sp->_prec = 0;
		while (*_p >= '0' && *_p <= '9') {
			o_sp->_prec = o_sp->_prec * 10 + (*_p++ - '0');
			if (o_sp->_prec > (i32)ARK_IO_PRINT_MAX_PREC) return nullptr;
		}
	}
	if (*_p && *_p != '}') o_sp->_type = *_p++;
	return *_p == '}' ? _p + 1 : nullptr;
}

/* "{}" auto index, "{N}" explicit index (may be mixed with spec: "{1:>8}"),
 * "{{" "}}" escapes. */
ARKINTERNAL fault run_fmt (ark_io_sink* __noalias__ _s, CString _fmt, usz _argc, const ark_io_expr* __noalias__ _e) {
	usz	 next  = 0;
	bool autoi = false, manual = false;

	for (Char* p = _fmt; *p;) {
		Char* lit = p;
		while (*p && *p != '{' && *p != '}')
			++p;
		ark_propagate_fault (ark_io_sink_put (_s, lit, (usz)(p - lit)));
		if (!*p) break;

		if (*p == '}') {
			if (p[1] != '}') return ark_fault (ARK_IO_BADFMT);
			ark_propagate_fault (ark_io_sink_put (_s, "}", 1));
			p += 2;
			continue;
		}
		if (p[1] == '{') {
			ark_propagate_fault (ark_io_sink_put (_s, "{", 1));
			p += 2;
			continue;
		}
		++p; /* past '{' */

		usz idx;
		if (*p >= '0' && *p <= '9') {
			idx	   = 0;
			manual = true;
			while (*p >= '0' && *p <= '9') {
				idx = idx * 10 + (usz)(*p++ - '0');
				if (idx > 0xFFFF) return ark_fault (ARK_IO_BADFMT);
			}
		} else {
			idx	  = next++;
			autoi = true;
		}
		if (autoi && manual) return ark_fault (ARK_IO_BADFMT);

		ark_io_spec sp = {._prec = -1};
		if (*p == ':') {
			p = parse_spec (p + 1, &sp);
			if (!p) return ark_fault (ARK_IO_BADFMT);
		} else if (*p == '}') {
			++p;
		} else {
			return ark_fault (ARK_IO_BADFMT);
		}
		if (idx >= _argc) return ark_fault (ARK_IO_IVARGC);
		ark_propagate_fault (fmt_expr (_s, &sp, &_e[idx]));
	}
	if (!manual && next != _argc) return ark_fault (ARK_IO_IVARGC); /* strict: no unused args in auto mode */
	return $SUCCESS;
}

ARKINTERNAL fault run_plain (ark_io_sink* __noalias__ _s, usz _argc, const ark_io_expr* __noalias__ _e) {
	static const ark_io_spec def = {._prec = -1};
	for (usz i = 0; i < _argc; ++i) {
		if (i) ark_propagate_fault (ark_io_sink_put (_s, " ", 1));
		ark_propagate_fault (fmt_expr (_s, &def, &_e[i]));
	}
	return $SUCCESS;
}

/* ---- sinks -------------------------------------------------------------------- */

struct io_sink_buff {
	ark_io_sink base;
	char*		buff;
	sz			cap, len;
};

struct io_sink_stream {
	ark_io_sink base;
	FILE*		stream;
};

ARKINTERNAL fault write_stream (ark_io_sink* __noalias__ _s, CString __noalias__ _p, usz _n) {
	return fwrite_unlocked (_p, 1, _n, ((struct io_sink_stream*)_s)->stream) == _n ? $SUCCESS
																				   : ark_fault (ARK_IO_WRITE_FAILED);
}

ARKINTERNAL fault write_buff (ark_io_sink* __noalias__ _s, CString __noalias__ _p, usz _n) {
	struct io_sink_buff* b = (struct io_sink_buff*)_s;
	$likely (b->len + 1 < b->cap) { /* keep room for '\0'; keep counting after that */
		usz room = b->cap - 1 - b->len;
		usz k	 = _n < room ? _n : room;
		ARK_MEMMOVE (b->buff + b->len, _p, k);
		b->len += k;
	}
	return $SUCCESS;
}

/* ---- engine --------------------------------------------------------------------- */

ARKEXPORT fault
ark_io_emit_fn (ark_io_sink* __noalias__ _s, CString __restrict__ _fmt, sz _n, ark_variadic (ark_io_expr, _n, _args)) {
	if (_args[_n - 1].tag != ARK_IO_TT_SENTINEL) return ark_fault (ARK_IO_IVARGC);
	usz argc = (usz)(_n - 1);

	if (!_s->_dry) { /* validation pass: a bad call writes nothing */
		sz base		   = _s->_total;
		_s->_dry	   = true;
		defer _s->_dry = false;
		if (_fmt) {
			ark_propagate_fault (run_fmt (_s, _fmt, argc, _args));
		} else {
			ark_propagate_fault (run_plain (_s, argc, _args));
		}
		_s->_total = base;
	}
	return _fmt ? run_fmt (_s, _fmt, argc, _args) : run_plain (_s, argc, _args);
}

ARKEXPORT fault ark_io_sink_flush (ark_io_sink* _s) {
	if (!_s->_staged) return $SUCCESS;
	usz n		= _s->_staged;
	_s->_staged = 0; /* reset first: a failed write must not be retried with the same bytes */
	return _s->write (_s, _s->_stage, n);
}

ARKEXPORT fault ark_io_sink_put (ark_io_sink* __noalias__ _s, CString _p, usz _n) {
	if (_n == 0) return $SUCCESS;

	_s->_total += _n;
	if (_s->_dry) return $SUCCESS;
	if (!_s->_stage) return _s->write (_s, _p, _n); /* unstaged sink, or no print call owns a stage */

	if (_n > ARK_IO_STAGE_SIZE - _s->_staged) {
		ark_propagate_fault (ark_io_sink_flush (_s));
		if (_n >= ARK_IO_STAGE_SIZE) return _s->write (_s, _p, _n); /* big chunk: bypass the stage */
	}
	ARK_MEMCPY (_s->_stage + _s->_staged, _p, _n);
	_s->_staged += _n;
	return $SUCCESS;
}

ARKEXPORT ark_io_print_expect ark_io_sink_print (
	ark_io_sink* __noalias__ _s,
	ark_io_print_flags		 _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
) {
	char stage[ARK_IO_STAGE_SIZE];
	sz	 base = _s->_total;

	/* only the outermost call stages; a printer re-entering keeps the outer stage */
	bool own = _s->_buffered && !_s->_stage;
	if (own) {
		_s->_stage	= stage;
		_s->_staged = 0;
	}

	fault e = ark_io_emit_fn (_s, _fmt, _n, _args);
	if (!e && (_fl & ARK_IO_PF_NEWLINE)) e = ark_io_sink_put (_s, "\n", 1);

	if (own) {
		fault fe   = ark_io_sink_flush (_s); /* flush even after an error: keeps output order truthful */
		_s->_stage = nullptr;				 /* never leave a pointer into a dead stack frame */
		if (!e) e = fe;
	}
	ark_propagate_fault (ARK_IO_WRITTEN, e);
	return ark_expected (ARK_IO_WRITTEN, _s->_total - base);
}

ARKEXPORT ark_io_print_expect ark_io_fprint_fn (
	FILE* __noalias__  _f,
	ark_io_print_flags _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
) {
	/* stream sinks stage: one fwrite_unlocked per line instead of one per fragment */
	struct io_sink_stream ss = {.base = {.write = write_stream, ._buffered = true}, .stream = _f};
	flockfile (_f); /* the whole line is one atomic unit w.r.t. other threads */
	defer funlockfile (_f);
	return ark_io_sink_print (&ss.base, _fl, _fmt, _n, _args);
}

ARKEXPORT ark_io_print_expect ark_io_snprint_fn (
	char* __nullable__ _buff,
	sz				   _cap,
	ark_io_print_flags _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
) {
	/* memory sinks don't stage: write_buff is already just a memmove */
	struct io_sink_buff bs = {.base = {.write = write_buff, ._buffered = false}, .buff = _buff, .cap = _cap};

	auto r = ark_io_sink_print (&bs.base, _fl, _fmt, _n, _args);

	if (_cap) _buff[bs.len] = '\0'; /* always terminated, even on error */
	return r;
}

#undef normalize
#undef is_align

ARK_END
