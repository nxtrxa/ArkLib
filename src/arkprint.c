#import "io/arkprint.h"

#import <bits/types/mbstate_t.h>
#import <locale.h>
#import <math.h>
#import <string.h>
#import <uchar.h>

ARK_BEGIN

ARKINTERNAL fault wcstr_to_cstr (cstring o_cstr, WCString __noalias__ i_wcstr, usz* o_n) {
	setlocale (LC_ALL, "");

	sz bytes = wcstombs (nullptr, i_wcstr, 0);
	if (bytes < 0) return ark_fault (ARK_IO_BAD_WCSTR, "`wsctombs` failed");

	*o_n = wcstombs (o_cstr, i_wcstr, bytes + 1);

	return $SUCCESS;
}

ARKINTERNAL fault pad (ark_io_sink* s, char ch, usz n) {
	char blk[32];
	memset (blk, ch, sizeof (blk));
	while (n) {
		usz k = n < sizeof (blk) ? n : sizeof (blk);
		ark_propagate_fault (ark_io_sink_put (s, blk, k));
		n -= k;
	}
	return $SUCCESS;
}

ARKINTERNAL void split_pad (char align, char dflt, usz w, usz* l, usz* r) {
	switch (align ? align : dflt) {
		case '<':
			*l = 0;
			*r = w;
			break;
		case '^':
			*l = w / 2;
			*r = w - *l;
			break;
		default:
			*l = w;
			*r = 0;
			break;
	}
}

/* Width counts BYTES, not display columns. */
ARKINTERNAL fault
emit_padded (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, char dflt, CString __noalias__ p, usz n) {
	usz l, r;
	split_pad (sp->align, dflt, sp->width > n ? sp->width - n : 0, &l, &r);
	char fill = sp->fill ? sp->fill : ' ';
	ark_propagate_fault (pad (s, fill, l));
	ark_propagate_fault (ark_io_sink_put (s, p, n));
	return pad (s, fill, r);
}

ARKINTERNAL fault emit_number (
	ark_io_sink* __noalias__	   s,
	const ark_io_spec* __noalias__ sp,
	char						   sign,
	CString __noalias__			   prefix,
	CString __noalias__			   dig,
	usz							   nd,
	bool						   zero_ok
) {
	usz sl = sign != 0, pl = ARK_STRLEN (prefix), body = sl + pl + nd;
	usz w = sp->width > body ? sp->width - body : 0;

	if (sp->zero && zero_ok && !sp->align) { /* sign, prefix, zeros, digits */
		if (sl) ark_propagate_fault (ark_io_sink_put (s, &sign, 1));
		ark_propagate_fault (ark_io_sink_put (s, prefix, pl));
		ark_propagate_fault (pad (s, '0', w));
		return ark_io_sink_put (s, dig, nd);
	}
	usz l, r;
	split_pad (sp->align, '>', w, &l, &r);
	char fill = sp->fill ? sp->fill : ' ';
	ark_propagate_fault (pad (s, fill, l));
	if (sl) ark_propagate_fault (ark_io_sink_put (s, &sign, 1));
	ark_propagate_fault (ark_io_sink_put (s, prefix, pl));
	ark_propagate_fault (ark_io_sink_put (s, dig, nd));
	return pad (s, fill, r);
}

/* ---- per-type formatting ------------------------------------------------- */

#define normalize(M, B)                                                                                                \
	do {                                                                                                               \
		o_buff[--i]	  = _digs[(u32)((M) & ((1u << (B)) - 1u))];                                                        \
		M			>>= B;                                                                                             \
	} while (M)

ARKINTERNAL usz fill_digs (char* __noalias__ o_buff, usz _sz, u128 _mag, u32 _base, CString __noalias__ _digs) {
	usz i = _sz;

	if (_mag <= UINT64_MAX) { /* hot path */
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

	switch (_base) {
		case 16:
			normalize (_mag, 4);
			break;
		case 8:
			normalize (_mag, 3);
			break;
		case 2:
			normalize (_mag, 1);
			break;
		case 10:
			/*
			 * Pee 19-digit chunks. 10^19 fits in u64. and a u128 has at most 39 digits,
			 * so this runs at most twice: 1 libcall per chunk instead of 78.
			 */
			static constexpr u64 P19 = UINT64_C (10000000000000000000);
			while (_mag > UINT64_MAX) {
				u128 q = _mag / P19;
				u64	 c = (u64)(_mag - q * P19);
				_mag   = q;
				$for (k, (u32)19) {
					o_buff[--i]	 = _digs[c % 10];
					c			/= 10;
				}
			}
			u64 m = (u64)_mag;
			do {
				o_buff[--i]	 = _digs[m % 10];
				m			/= 10;
			} while (m);
			break;
		default:
			ark_pp_if_else (ARKLIB_DEBUG_BUILD, unreachable ();, ARK_TRAP ();)
	}
	return i;
}

ARKINTERNAL fault fmt_integer (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, bool neg, u128 mag) {
	u32		base   = 10;
	CString prefix = "", digs = "0123456789abcdef";
	switch (sp->type) {
		case 'x':
			base = 16;
			if (sp->alt) prefix = "0x";
			break;
		case 'X':
			base = 16;
			digs = "0123456789ABCDEF";
			if (sp->alt) prefix = "0X";
			break;
		case 'o':
			base = 8;
			if (sp->alt) prefix = "0o";
			break;
		case 'b':
			base = 2;
			if (sp->alt) prefix = "0b";
			break;
		default:
			break;
	}
	char buff[128]; /* 128 binary digits is the worst case */
	usz	 i	  = fill_digs (buff, sizeof (buff), mag, base, digs);
	char sign = neg ? '-' : sp->plus ? '+' : 0;
	return emit_number (s, sp, sign, prefix, buff + i, sizeof (buff) - i, true);
}

ARKINTERNAL fault fmt_signed_int (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, i128 x) {
	bool neg = x < 0;
	return fmt_integer (s, sp, neg, neg ? 0 - (u128)x : (u128)x);
}

/* The C format string is BUILT here from a validated spec; callers never supply
 * one. Decimal point follows the current C locale. */
ARKINTERNAL fault fmt_float (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, double x) {
	char f[8];
	usz	 k = 0;
	f[k++] = '%';
	if (sp->plus) f[k++] = '+';
	if (sp->alt) f[k++] = '#';
	f[k++] = '.';
	f[k++] = '*';
	f[k++] = sp->type ? sp->type : 'g';
	f[k]   = '\0';

	char out[512];											 /* DBL_MAX with %f is 309 digits; prec is capped at 99 */
	i32	 len = snprintf (out, sizeof (out), f, sp->prec, x); /* prec < 0 == omitted */
	if (len < 0 || (usz)len >= sizeof (out)) return ark_fault (ARK_IO_BADFMT);

	char	sign = 0;
	CString d	 = out;
	usz		nd	 = (usz)len;
	if (out[0] == '+' || out[0] == '-') {
		sign = out[0];
		++d;
		--nd;
	}
	return emit_number (s, sp, sign, "", d, nd, isfinite (x));
}

ARKINTERNAL fault fmt_cstr (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, CString __restrict__ str) {
	if (!str) str = "(null)";
	usz n = 0, cap = sp->prec >= 0 ? (usz)sp->prec : SIZE_MAX; /* may cut UTF-8 mid-sequence */
	while (n < cap && str[n])
		++n;
	return emit_padded (s, sp, '<', str, n);
}

ARKINTERNAL fault
fmt_wcstr (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, WCString __restrict__ wcstr) {
	if (!wcstr) wcstr = L"(null)";
	usz	 n = 0, cap = sp->prec >= 0 ? (usz)sp->prec : SIZE_MAX;
	char cstr[512] = {};
	ark_propagate_fault (wcstr_to_cstr (cstr, wcstr, &n));
	if (n > cap) n = cap;
	return emit_padded (s, sp, '<', cstr, n);
}

ARKINTERNAL fault fmt_strn (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, CString str, sz n) {
	if (!str && n) return ark_fault (ARK_IO_NULL_DATA);
	if (sp->prec >= 0 && sp->prec < n) n = sp->prec;
	return emit_padded (s, sp, '<', str, n);
}

/* Which specs are legal for which type. Checked BEFORE any byte is written. */
ARKINTERNAL bool ckd_spec (const ark_io_spec* __noalias__ sp, ark_io_expr_tag t) {
	static CString const allowed[] = {
		[ARK_IO_TT_BOOL]  = "sdxXob",
		[ARK_IO_TT_CHAR]  = "cdxXob",
		[ARK_IO_TT_INT]	  = "dxXob",
		[ARK_IO_TT_UINT]  = "dxXob",
		[ARK_IO_TT_I128]  = "dxXob",
		[ARK_IO_TT_U128]  = "dxXob",
		[ARK_IO_TT_FLOAT] = "fFeEgGaA",
		[ARK_IO_TT_CSTR]  = "s",
		[ARK_IO_TT_WCSTR] = "ws",
		[ARK_IO_TT_STRN]  = "s",
		[ARK_IO_TT_WSTRN] = "ws",
		[ARK_IO_TT_PTR]	  = "p",
		[ARK_IO_TT_NULL]  = "s",
	};
	const bool text = t == ARK_IO_TT_CSTR || t == ARK_IO_TT_STRN;

	if (t == ARK_IO_TT_CUSTOM) return true; /* the callback validates its own spec */
	if (t < 0 || t >= (sz)countof (allowed) || !allowed[t]) return false;
	if (!strchr (allowed[t], sp->type)) return false; /* type 0 matches the NUL: "default" is always allowed */
	if (sp->prec >= 0 && t != ARK_IO_TT_FLOAT && !text) return false;
	if (text && (sp->plus || sp->zero || sp->alt)) return false;
	return true;
}

ARKINTERNAL fault
fmt_expr (ark_io_sink* __noalias__ s, const ark_io_spec* __noalias__ sp, const ark_io_expr* __noalias__ e_) {
	if (!ckd_spec (sp, e_->tag)) return ark_fault (ARK_IO_IVSPEC);
	if (s->dry) return 0;

	switch (e_->tag) {
		case ARK_IO_TT_BOOL:
			if (sp->type == 0 || sp->type == 's') {
				CString t = e_->b ? "true" : "false";
				return emit_padded (s, sp, '<', t, ARK_STRLEN (t));
			}
			return fmt_integer (s, sp, false, e_->b);
		case ARK_IO_TT_CHAR:
			if (sp->type == 0 || sp->type == 'c') {
				char c = (char)e_->c;
				return emit_padded (s, sp, '<', &c, 1);
			}
			return fmt_signed_int (s, sp, e_->c);
		case ARK_IO_TT_INT:
			return fmt_signed_int (s, sp, e_->i);
		case ARK_IO_TT_UINT:
			return fmt_integer (s, sp, false, e_->u);
		case ARK_IO_TT_I128:
			return fmt_signed_int (s, sp, e_->lld);
		case ARK_IO_TT_U128:
			return fmt_integer (s, sp, false, e_->llu);
		case ARK_IO_TT_FLOAT:
			return fmt_float (s, sp, e_->f);
		case ARK_IO_TT_CSTR:
			return fmt_cstr (s, sp, e_->cs);
		case ARK_IO_TT_WCSTR:
			return fmt_wcstr (s, sp, e_->wcs);
		case ARK_IO_TT_STRN:
			return fmt_strn (s, sp, e_->sn.data, e_->sn.len);
		case ARK_IO_TT_NULL:
			return fmt_cstr (s, sp, "nullptr");
		case ARK_IO_TT_PTR: {
			ark_io_spec q = *sp;
			q.type		  = 'x';
			q.alt		  = true;
			return fmt_integer (s, &q, false, (uintptr_t)e_->p);
		}
		case ARK_IO_TT_CUSTOM:
			return e_->g.printer (s, sp, e_->g._obj);
		case ARK_IO_TT_SENTINEL:
			break;
	}
	return ark_fault (ARK_IO_IVSPEC, "no match");
}

#define is_align(C) ((C) == '<' || (C) == '>' || (C) == '^')

/* p points just after ':'. Returns the pointer just after '}' or nullptr. */
ARKINTERNAL Char* parse_spec (CString __noalias__ p, ark_io_spec* __noalias__ sp) {
	*sp = (ark_io_spec) {.prec = -1};

	if (p[0] && p[0] != '}' && is_align (p[1])) {
		sp->fill   = p[0];
		sp->align  = p[1];
		p		  += 2;
	} else if (is_align (p[0])) {
		sp->align = p[0];
		++p;
	}

	for (;; ++p) {
		switch (*p) {
			case '+':
				sp->plus = true;
				continue;
			case '#':
				sp->alt = true;
				continue;
			case '0':
				sp->zero = true;
				continue;
			default:
				break;
		}
		break;
	}
	while (*p >= '0' && *p <= '9') {
		sp->width = sp->width * 10 + (u32)(*p++ - '0');
		if (sp->width > ARK_IO_PRINT_MAX_FIELD) return nullptr;
	}
	if (*p == '.') {
		++p;
		if (!(*p >= '0' && *p <= '9')) return nullptr;
		sp->prec = 0;
		while (*p >= '0' && *p <= '9') {
			sp->prec = sp->prec * 10 + (*p++ - '0');
			if (sp->prec > (i32)ARK_IO_PRINT_MAX_PREC) return nullptr;
		}
	}
	if (*p && *p != '}') sp->type = *p++;
	return *p == '}' ? p + 1 : nullptr;
}

/* "{}" auto index, "{N}" explicit index (may be mixed with spec: "{1:>8}"),
 * "{{" "}}" escapes. */
ARKINTERNAL fault run_fmt (ark_io_sink* __noalias__ s, CString fmt, usz argc, const ark_io_expr* __noalias__ e) {
	usz	 next  = 0;
	bool autoi = false, manual = false;

	for (Char* p = fmt; *p;) {
		Char* lit = p;
		while (*p && *p != '{' && *p != '}')
			++p;
		ark_propagate_fault (ark_io_sink_put (s, lit, (usz)(p - lit)));
		if (!*p) break;

		if (*p == '}') {
			if (p[1] != '}') return ark_fault (ARK_IO_BADFMT);
			ark_propagate_fault (ark_io_sink_put (s, "}", 1));
			p += 2;
			continue;
		}
		if (p[1] == '{') {
			ark_propagate_fault (ark_io_sink_put (s, "{", 1));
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

		ark_io_spec sp = {.prec = -1};
		if (*p == ':') {
			p = parse_spec (p + 1, &sp);
			if (!p) return ark_fault (ARK_IO_BADFMT);
		} else if (*p == '}') {
			++p;
		} else {
			return ark_fault (ARK_IO_BADFMT);
		}
		if (idx >= argc) return ark_fault (ARK_IO_IVARGC);
		ark_propagate_fault (fmt_expr (s, &sp, &e[idx]));
	}
	if (!manual && next != argc) return ark_fault (ARK_IO_IVARGC); /* strict: no unused args in auto mode */
	return 0;
}

ARKINTERNAL fault run_plain (ark_io_sink* s, usz argc, const ark_io_expr* e) {
	static const ark_io_spec def = {.prec = -1};
	for (usz i = 0; i < argc; ++i) {
		if (i) ark_propagate_fault (ark_io_sink_put (s, " ", 1));
		ark_propagate_fault (fmt_expr (s, &def, &e[i]));
	}
	return $SUCCESS;
}

struct io_sink_buff {
	ark_io_sink base;
	char*		buff;
	sz			cap, len;
};

struct io_sink_stream {
	ark_io_sink base;
	FILE*		stream;
};

ARKINTERNAL fault write_stream (ark_io_sink* __noalias__ s, CString __noalias__ p, usz n) {
	return fwrite_unlocked (p, 1, n, ((struct io_sink_stream*)s)->stream) == n ? $SUCCESS
																			   : ark_fault (ARK_IO_WRITE_FAILED);
}

ARKINTERNAL fault write_buff (ark_io_sink* __noalias__ s, CString __noalias__ p, usz n) {
	struct io_sink_buff* b = (struct io_sink_buff*)s;
	$likely (b->len + 1 < b->cap) { /* keep room for '\0'; keep counting after that */
		usz room = b->cap - 1 - b->len;
		usz k	 = n < room ? n : room;
		ARK_MEMMOVE (b->buff + b->len, p, k);
		b->len += k;
	}
	return $SUCCESS;
}

ARKEXPORT fault
ark_io_emit_fn (ark_io_sink* __noalias__ s, CString __restrict__ fmt, sz n, ark_variadic (ark_io_expr, n, args)) {
	if (args[n - 1].tag != ARK_IO_TT_SENTINEL) return ark_fault (ARK_IO_IVARGC);
	usz argc = (usz)(n - 1);

	if (!s->dry) {
		sz base		 = s->total;
		s->dry		 = true;
		defer s->dry = false;
		if (fmt) {
			ark_propagate_fault (run_fmt (s, fmt, argc, args));
		} else {
			ark_propagate_fault (run_plain (s, argc, args));
		}
		s->total = base;
	}
	return fmt ? run_fmt (s, fmt, argc, args) : run_plain (s, argc, args);
}

ARKAPI fault ark_io_sink_flush (ark_io_sink* _s) {
	if (!_s->staged) return $SUCCESS;
	usz n	   = _s->staged;
	_s->staged = 0;
	return _s->write (_s, _s->stage, n);
}

ARKEXPORT fault ark_io_sink_put (ark_io_sink* __noalias__ s, CString __noalias__ p, usz n) {
	if (n == 0) return $SUCCESS;

	s->total += n;
	if (s->dry) return $SUCCESS;
	if (!s->stage) return s->write (s, p, n);

	if (n > ARK_IO_STAGE_SIZE - s->staged) {
		ark_propagate_fault (ark_io_sink_flush (s));
		if (n >= ARK_IO_STAGE_SIZE) return s->write (s, p, n);
	}
	ARK_MEMCPY (s->stage + s->staged, p, n);
	s->staged += n;

	return $SUCCESS;
}

ARKEXPORT ark_io_print_expect ark_io_sink_print (
	ark_io_sink* __noalias__ _s,
	ark_io_print_flags		 _fl,
	CString __noalias__		 _fmt,
	sz						 _n,
	ark_variadic (ark_io_expr, _n, _args)
) {
	char stage[ARK_IO_STAGE_SIZE];
	sz	 base = _s->total;

	bool own = _s->buffered && !_s->stage;
	if (own) {
		_s->stage  = stage;
		_s->staged = 0;
	}

	fault e = ark_io_emit_fn (_s, _fmt, _n, _args);
	if (!e && (_fl & ARK_IO_PF_NEWLINE)) e = ark_io_sink_put (_s, "\n", 1);

	if (own) {
		fault fe  = ark_io_sink_flush (_s);
		_s->stage = nullptr;
		if (!e) e = fe;
	}
	ark_propagate_fault (ARK_IO_WRITTEN, e);
	return ark_expected (ARK_IO_WRITTEN, _s->total - base);
}

ARKEXPORT ark_io_print_expect ark_io_fprint_fn (
	FILE* __nonnull__ stream, ark_io_print_flags fl, CString __restrict__ fmt, sz n, ark_variadic (ark_io_expr, n, args)
) {
	struct io_sink_stream ss = {.base = {.write = write_stream, .buffered = false}, .stream = stream};
	flockfile (stream); /* the whole line is one atomic unit w.r.t. other threads */
	defer funlockfile (stream);
	return ark_io_sink_print (&ss.base, fl, fmt, n, args);
}

ark_io_print_expect ark_io_snprint_fn (
	char* __nullable__ buff,
	sz				   cap,
	ark_io_print_flags flags,
	CString __restrict__ fmt,
	sz n,
	ark_variadic (ark_io_expr, n, args)
) {
	struct io_sink_buff bs = {.base = {.write = write_buff, .buffered = false}, .buff = buff, .cap = cap};

	auto r = ark_io_sink_print (&bs.base, flags, fmt, n, args);

	if (cap) buff[bs.len] = '\0'; /* always terminated, even on error */
	return r;
}

ARK_END
