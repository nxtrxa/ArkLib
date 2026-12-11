#import <ctype.h>
#include <wchar.h>

#import "algorithms/bmh.h"
#import "allocators/arkarena_allocator.h"
#import "collections/arkarray.h"
#import "core/arkbstring.h"
#import "core/arkosstring.h"
#import "core/arkosstring_view.h"
#import "core/arkstring.h"
#import "core/arkstring_view.h"
#import "core/arkwstring.h"
#import "core/arkwstring_view.h"
#import "core/arkzstring.h"

ARK_BEGIN

ARKLIB_PRAGMA_PUSH
ARKLIB_PRAGMA_IGNORE ("-Wunused-const-variable")
ARKLIB_PRAGMA_IGNORE ("-Wunused-parameter")
ARKLIB_PRAGMA_IGNORE ("-Wreturn-type")

/*
 * INTERNAL API IMPLEMENTATION
 */

#define expand(Str) (cstring*)&(Str)->_data, &_s->_len

ARKINTERNAL
ark_expect (STRADUP, cstring __nullable__) stradup (
	ark_allocator _allocator, CString __noalias__ _cstr, sz _len, sz cap_
) {
	cstring _s = ark_allocator_calloc (_allocator, cap_, 1);
	if (!_s) return ark_unexpected (STRADUP, ARK_STRING_OUT_OF_MEMORY);
	ARK_MEMCPY (_s, _cstr, _len);
	return ark_expected (STRADUP, _s);
}

ARKINTERNAL __decl_inline__ u0 strtolower (cstring __noalias__ _s, sz _len) {
	$for (i, _len) {
		_s[i] = tolower ((uchar)_s[i]);
	}
}

ARKINTERNAL __decl_inline__ u0 strtoupper (cstring __noalias__ _s, sz _len) {
	$for (i, _len) {
		_s[i] = toupper ((uchar)_s[i]);
	}
}

ARKINTERNAL __decl_inline__ ark_string_view strlchop (CString* __noalias__ _s, sz* __noalias__ _len, sz _n) {
	_n	   = ark_math_min (*_len, _n);
	*_s	  += _n;
	*_len -= _n;
	return (ark_string_view) {._data = *_s - _n, ._len = _n};
}

ARKINTERNAL __decl_inline__ ark_string_view strlchop_owned (cstring* __noalias__ _s, sz* __noalias__ _len, sz _n) {
	_n = ark_math_min (*_len, _n);
	ARK_MEMMOVE (*_s, *_s + _n, *_len);
	*_len -= _n;
	return (ark_string_view) {._data = *_s - _n, ._len = _n};
}

ARKINTERNAL __decl_inline__ ark_string_view strrchop (cstring* __noalias__ _s, sz* __noalias__ _len, sz _n) {
	_n	   = ark_math_min (*_len, _n);
	*_len -= _n;
	return (ark_string_view) {._data = *_s + *_len, ._len = _n};
}

ARKINTERNAL __decl_inline__ ark_string_view strdchop (cstring* __nonnull__ _s, sz* __noalias__ _len, Char _delim) {
	sz		  len = *_len;
	Char*	  p	  = ARK_MEMCHR (*_s, _delim, len);
	ptrdiff_t pos = p ? (ptrdiff_t)(p - *_s) : len;
	*_len		  = pos;
	return (ark_string_view) {._data = *_s + pos, ._len = len - pos};
}

ARKINTERNAL __decl_inline__ ark_string_view
strpchop (cstring* __nonnull__ _s, sz* __noalias__ slen_, CString __noalias__ _patt, sz plen_) {
	sz offset = 0;
	sz len	  = *slen_;
	while (offset < len) {
		if (strncmp (*_s + offset, _patt, plen_) == 0) {
			*slen_ = offset;
			return (ark_string_view) {._data = *_s + offset + plen_, ._len = len - offset - plen_};
		}
		offset++;
	}
	return ark_null_string (ark_string_view);
}

ARKINTERNAL __decl_inline__ u0 strltrim (cstring* __noalias__ _s, sz* __noalias__ _len) {
	sz i = 0;
	while (i < *_len && isspace ((uchar)(*_s)[i])) {
		i++;
	}
	*_s	  += i;
	*_len -= i;
}

ARKINTERNAL __decl_inline__ u0 strltrim_owned (cstring* __noalias__ _s, sz* __noalias__ _len) {
	sz i = 0;
	while (i < *_len && isspace ((uchar)(*_s)[i])) {
		i++;
	}
	if (i) {
		*_len -= i;
		ARK_MEMMOVE (*_s, *_s + i, *_len);
	}
}

ARKINTERNAL __decl_inline__ u0 strrtrim (cstring* __noalias__ _s, sz* __noalias__ _len) {
	sz i = 0;
	while (i < *_len && isspace ((uchar)(*_s)[i])) {
		i++;
	}
	if (i) {
		*_len -= i + 1;
	}
}

ARKINTERNAL __decl_inline__ Char* strflo (cstring _haystack, sz _hlen, CString _needle, sz _nlen) {
	sz offset = _hlen + _nlen;
	while (offset) {
		if (ARK_STRNCMP (_haystack + offset, _needle, _nlen) == 0) {
			return _haystack + offset;
		}
		offset--;
	}
	return nullptr;
}

ARKINTERNAL __decl_inline__ Char*
strfno_fr (cstring __noalias__ _haystack, sz _hlen, CString __noalias__ _needle, sz _nlen, sz _nth) {
	sz offset = _hlen + _nlen;
	sz occs	  = 0;
	while (offset) {
		if (ARK_STRNCMP (_haystack + offset, _needle, _nlen) == 0) {
			if (occs == _nth) {
				return _haystack + offset;
			}
			occs++;
		}
		offset--;
	}
	return nullptr;
}

ARKINTERNAL __decl_inline__ Char*
strfno_fl (cstring __noalias__ _haystack, sz _hlen, CString __noalias__ _needle, sz _nlen, sz _nth) {
	sz offset = 0;
	sz occs	  = 0;
	while (offset < _hlen + _nlen) {
		if (ARK_STRNCMP (_haystack + offset, _needle, _nlen) == 0) {
			if (occs == _nth) {
				return _haystack + offset;
			}
			occs++;
		}
		offset++;
	}
	return nullptr;
}

ARK_BEGIN_IMPL (ark_string)

static constexpr f64 STRING_GROW_FACTOR = 1.5f;

static constexpr f64 STRING_SHRINK_FACTOR = 0.6f;

static constexpr f64 STRING_SHRINK_THRESHOLD = 0.3;

#define STRGROW(Str_)	((Str_)->_capacity * STRING_GROW_FACTOR)
#define STRSHRINK(Str_) ((Str_)->_capacity * STRING_SHRINK_FACTOR)

ARKEXPORT __decl_overloadable__ ark_expect_string
ark_make_string (ark_allocator _allocator, CString __noalias__ _cstr, sz _len, sz cap_) {
	$assert_internal (_cstr, "null C string");
	$assert_internal (_len > 0, "LEN represents the size of CSTR");
	$assert_internal (cap_ > 0, "CAP is the total size in bytes to be allocatoed");

	cap_		 = ark_math_max (cap_, _len + 1);
	cstring data = ark_propagate_unexpected (ARK_STRING, stradup (_allocator, _cstr, _len, cap_));
	return ark_expected (
		ARK_STRING, (ark_string) {._data = data, ._allocator = _allocator, ._len = _len, ._capacity = cap_}
	);
}

ARKEXPORT u0 ark_destroy_string_fn (ark_string* __noalias__ _s) {
	ark_allocator_dealloc (_s->_allocator, _s->_data);
	*_s = (ark_string) {};
}

ARKEXPORT fault ark_strreserve (ark_string* __noalias__ _s, sz new_cap_) {
	cstring data = ark_allocator_calloc (_s->_allocator, new_cap_, 1);
	if (!data) ark_fault (ARK_STRING_OUT_OF_MEMORY);

	ARK_MEMMOVE (data, _s->_data, ark_math_min (new_cap_, _s->_len));
	ark_allocator_dealloc (_s->_allocator, _s->_data);
	_s->_data	  = data;
	_s->_capacity = new_cap_;
	return $SUCCESS;
}

ARKEXPORT fault ark_strtrunc (ark_string* __noalias__ _s) {
	if (_s->_capacity >= _s->_len + 1) {
		_s->_data[_s->_len] = '\0';
		return $SUCCESS;
	} else {
		return ark_strrappend_back (_s, (Char)'\0');
	}
}

ARKEXPORT __decl_overloadable__ ark_string* __nullable__
ark_strcopy (ark_string* __noalias__ dest_, ark_string_view src_) {
	if (dest_->_capacity >= src_._len + 1) {
		ARK_MEMCPY (dest_->_data, src_._data, src_._len);
		dest_->_len = src_._len;
		return dest_;
	} else {
		ark_strreserve (dest_, src_._len + 1);
		cstring data
			= $catch_discard (stradup (dest_->_allocator, src_._data, src_._len, src_._len + 1), { return nullptr; });
		dest_->_data	 = ARK_STRCPY (data, src_._data);
		dest_->_capacity = src_._len + 1;
		dest_->_len		 = src_._len;
		return dest_;
	}
}

ARKEXPORT __decl_overloadable__ ark_string* __nullable__
ark_strcopy (ark_string* __noalias__ dest_, CString __noalias__ src_) {
	sz src_len = ARK_STRLEN (src_);
	if (dest_->_capacity >= src_len + 1) {
		ARK_MEMCPY (dest_->_data, src_, src_len);
		dest_->_len = src_len;
		return dest_;
	} else {
		ark_strreserve (dest_, src_len + 1);
		cstring data = $catch_discard (stradup (dest_->_allocator, src_, src_len, src_len + 1), { return nullptr; });
		dest_->_data = ARK_STRCPY (data, src_);
		dest_->_capacity = src_len + 1;
		dest_->_len		 = src_len;
		return dest_;
	}
}

ARKEXPORT __decl_overloadable__ ark_string* __nullable__
ark_strncopy (ark_string* __noalias__ dest_, CString __noalias__ src_, sz _n) {
	sz src_len = ARK_STRLEN (src_);
	_n		   = ark_math_min (src_len, _n);
	if (dest_->_capacity >= _n + 1) {
		ARK_MEMCPY (dest_->_data, src_, _n);
		dest_->_len = _n;
		return dest_;
	} else {
		ark_strreserve (dest_, _n + 1);
		cstring data	 = $catch_discard (stradup (dest_->_allocator, src_, _n, _n + 1), { return nullptr; });
		dest_->_data	 = ARK_STRCPY (data, src_);
		dest_->_capacity = _n + 1;
		dest_->_len		 = _n;
		return dest_;
	}
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ _s, ark_string_view src_) {
	if (_s->_len > _s->_capacity - src_._len) {
		sz needed = ark_math_max (_s->_capacity + src_._len, STRGROW (_s));
		ark_propagate_fault (ark_strreserve (_s, needed));
	}
	ARK_MEMCPY (ark_string_end (*_s), src_._data, src_._len);
	_s->_len += src_._len;
	return $SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ _s, CString __noalias__ src_) {
	sz src_len = ARK_STRLEN (src_);
	if (_s->_len > _s->_capacity - src_len) {
		sz needed = ark_math_max (_s->_capacity + src_len, STRGROW (_s));
		ark_propagate_fault (ark_strreserve (_s, needed));
	}
	ARK_MEMCPY (ark_string_end (*_s), src_, src_len);
	_s->_len += src_len;
	return $SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ _s, Char src_) {
	if (_s->_len > _s->_capacity - 1) {
		ark_propagate_fault (ark_strreserve (_s, STRGROW (_s)));
	}
	_s->_data[_s->_len++] = src_;
	return $SUCCESS;
}


ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ _s, ark_string_view src_) {
	if (_s->_len > _s->_capacity - src_._len) {
		sz needed = ark_math_max (_s->_capacity + src_._len, STRGROW (_s));
		ark_propagate_fault (ark_strreserve (_s, needed));
	}
	ARK_MEMMOVE (_s->_data + src_._len, _s->_data, _s->_len);
	ARK_MEMCPY (_s->_data, src_._data, src_._len);
	_s->_len += src_._len;
	return $SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ _s, CString __noalias__ src_) {
	sz src_len = ARK_STRLEN (src_);
	if (_s->_len > _s->_capacity - src_len) {
		sz needed = ark_math_max (_s->_capacity + src_len, STRGROW (_s));
		ark_propagate_fault (ark_strreserve (_s, needed));
	}
	ARK_MEMMOVE (_s->_data + src_len, _s->_data, _s->_len);
	ARK_MEMCPY (_s->_data, src_, src_len);
	_s->_len += src_len;
	return $SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ _s, Char src_) {
	if (_s->_len > _s->_capacity - 1) {
		ark_propagate_fault (ark_strreserve (_s, STRGROW (_s)));
	}
	ARK_MEMMOVE (_s->_data + 1, _s->_data, _s->_len);
	_s->_data[0] = src_;
	_s->_len++;
	return $SUCCESS;
}

ARKEXPORT u0 ark_strerase_back (ark_string* __noalias__ _s, sz _n) {
	if (!_s->_len) return;
	_n		  = ark_math_min (_s->_len, _n);
	_s->_len -= _n;
	ARK_MEMSET (_s->_data + _s->_len, 0, _n);
}

ARKEXPORT u0 ark_strerase_front (ark_string* __noalias__ _s, sz _n) {
	if (!_s->_len) return;
	_n		  = ark_math_min (_s->_len, _n);
	_s->_len -= _n;
	ARK_MEMSET (_s->_data, 0, _n);
}


ARKEXPORT u0 ark_strtolower (ark_string* __noalias__ _s) {
	return strtolower (_s->_data, _s->_len);
}

ARKEXPORT u0 ark_strtoupper (ark_string* __noalias__ _s) {
	return strtoupper (_s->_data, _s->_len);
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strlchop (ark_string* __noalias__ _s, sz _n) {
	return strlchop_owned (expand (_s), _n);
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strrchop (ark_string* __noalias__ _s, sz _n) {
	return strrchop (expand (_s), _n);
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strdchop (ark_string* __noalias__ _s, Char _delim) {
	return strdchop (expand (_s), _delim);
}

ARKAPI __decl_overloadable__ ark_string_view ark_strpchop (ark_string* __noalias__ _s, ark_string_view _patt) {
	return strpchop (expand (_s), _patt._data, _patt._len);
}

ARKAPI __decl_overloadable__ ark_string_view ark_strpchop (ark_string* __noalias__ _s, CString __nonnull__ _patt) {
	return strpchop (&(_s)->_data, &_s->_len, _patt, ARK_STRLEN (_patt));
}
ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_string* __noalias__ _s) {
	strltrim_owned (expand (_s));
}

ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_string* __noalias__ _s) {
	strrtrim (expand (_s));
}

ARKEXPORT __decl_overloadable__ u0 ark_strtrim (ark_string* __noalias__ _s) {
	strltrim_owned (expand (_s));
	strrtrim (expand (_s));
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string _haystack, ark_string _needle) {
	return ARK_STRSTR (_haystack._data, _needle._data);
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string _haystack, CString __nonnull__ _needle) {
	return ARK_STRSTR (_haystack._data, _needle);
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string _haystack, Char _needle) {
	return ARK_INDEX (_haystack._data, _needle);
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string _haystack, ark_string _needle) {
	return strflo (_haystack._data, _haystack._len, _needle._data, _needle._len);
}

ARKEXPORT __decl_overloadable__ __decl_flatten__ Char* ark_strflo (ark_string _haystack, CString __nonnull__ _needle) {
	return strflo (_haystack._data, _haystack._len, _needle, ARK_STRLEN (_needle));
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string _haystack, Char _needle) {
	return ARK_RINDEX (_haystack._data, _needle);
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string _haystack, ark_string _needle, sz _nth) {
	if (_nth < 0) {
		return strfno_fl (_haystack._data, _haystack._len, _needle._data, _needle._len, ark_math_mod (_nth));
	} else {
		return strfno_fr (_haystack._data, _haystack._len, _needle._data, _needle._len, ark_math_mod (_nth));
	}
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string _haystack, CString __noalias__ _needle, sz _nth) {
	if (_nth < 0) {
		return strfno_fl (_haystack._data, _haystack._len, _needle, ARK_STRLEN (_needle), ark_math_mod (sz, _nth));
	} else {
		return strfno_fr (_haystack._data, _haystack._len, _needle, ARK_STRLEN (_needle), ark_math_mod (sz, _nth));
	}
}

ARKEXPORT __decl_overloadable__ __decl_flatten__ Char* ark_strfno (ark_string _haystack, Char _needle, sz _nth) { }


ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator _allocator, ark_string s1_, ark_string s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator _allocator, ark_string s1_, ark_string_view s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator _allocator, ark_string s1_, CString __nonnull__ s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (ark_string s1_, ark_string s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_string s1_, CString __nonnull__ s2_, ...) { }


ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strjoin (ark_allocator _allocator, ark_slice_t (ark_string) strs_, CString sep_) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_bstring
ark_strjoin (ark_slice_t (ark_string) strs_, CString sep_) { }

ARKEXPORT __decl_overloadable__ u0*
ark_strsplit_fn (ark_allocator _allocator, ark_string _s, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0*
ark_strsplit_fn (ark_allocator _allocator, ark_string _s, CString __nonnull__ pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string _s, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string _s, CString __nonnull__ pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0*
ark_strsplit_fn (ark_allocator _allocator, ark_string _s, Char _delim) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string _s, Char _delim) { }


ARKEXPORT __decl_overloadable__ struct ark_string_pair
ark_strsplit_at (ark_allocator _allocator, ark_string _s, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair
ark_strsplit_at (ark_allocator _allocator, ark_string _s, Char* __noalias__ _delim) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair ark_strsplit_at (ark_string _s, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair ark_strsplit_at (ark_string _s, Char* __noalias__ _delim) { }

ARK_END_IMPL (ark_string)


ARK_BEGIN_IMPL (ark_bstring)

ARK_BEGIN_IMPL (ark_wstring_view)

ARKEXPORT __decl_overloadable__ ark_wstring_view ark_make_wstring_view (WCString __noalias__ _wcstr, sz _len) {
	$assert_internal (_len <= (sz)wcslen (_wcstr), "wide string view specified length overflow source string");
	return (ark_wstring_view) {
		._data = _wcstr,
		._len  = _len,
	};
}

ARKEXPORT __decl_overloadable__ ark_wstring_view ark_make_wstring_view (WCString __noalias__ _wcstr) {
	return (ark_wstring_view) {
		._data = _wcstr,
		._len  = wcslen (_wcstr),
	};
}

ARK_END_IMPL (ark_wstring_view)
/*
 * INTERNAL API IMPLEMENTATION
 */

/*
 * PUBLIC API IMPLEMENTATION
 */

// ARKEXPORT __decl_overloadable__ ark_bstring ark_make_bstring (CString __noalias__ _cstr, sz _len) {
// 	return (ark_bstring) {
// 		._data = strdup (_cstr),
// 		._len  = _len,
// 	};
// }
//
// ARKEXPORT __decl_overloadable__ ark_bstring ark_make_bstring (CString __noalias__ _cstr) {
// 	return (ark_bstring) {
// 		._data = strdup (_cstr),
// 		._len  = strlen (_cstr),
// 	};
// }
//
// ARKEXPORT u0 ark_destroy_bstring (ark_bstring* _s) {
// 	ark_dealloc (_s->_data);
// 	_s->_len = 0;
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_bstring* __noalias__ _s) {
// 	if (ark_is_string_empty (*_s)) return;
// 	sz i = 0;
// 	while (i < _s->_len && isspace ((uchar)_s->_data[i])) {
// 		i++;
// 	}
// 	$likely (i > 0) {
// 		ARK_MEMMOVE (_s->_data, _s->_data + i, _s->_len - i);
// 		_s->_len -= i;
// 	}
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_bstring* __noalias__ _s) {
// 	if (ark_is_string_empty (*_s)) return;
// 	sz i = 0;
// 	while (i < _s->_len && isspace ((uchar)_s->_data[i])) {
// 		i++;
// 	}
// 	_s->_len -= i;
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strtrim (ark_bstring* __noalias__ _s) {
// 	ark_strltrim (_s);
// 	ark_strrtrim (_s);
// }
//
// ARK_END_IMPL (ark_bstring)
//
// ARK_BEGIN_IMPL (ark_string_view)
//
// /*
//  * INTERNAL API IMPLEMENTATION
//  */
//
// ARKINTERNAL __decl_overloadable__ ark_pair (cstring, sz, _data, _len) _vstrconcat_ (
// 	ark_allocator _allocator, ark_string_view s1_, ark_string_view s2_, va_list ss_
// ) {
// 	va_list ss_copy;
// 	va_copy (ss_copy, ss_);
//
// 	sz buff_sz = s1_._len + s2_._len;
// 	while (true) {
// 		ark_string_view s = va_arg (ss_copy, ark_string_view);
// 		if (ark_is_string_null (s)) break;
// 		buff_sz += s._len;
// 	}
// 	va_end (ss_copy);
//
// 	cstring buff = ark_allocator_calloc (_allocator, buff_sz, 1);
// 	if (!buff) return (akr_pair_t (cstring, sz)) {};
//
// 	sz offset = 0;
// 	$likely (!(ark_is_string_null (s1_) || ark_is_string_empty (s1_))) {
// 		ARK_MEMCPY (buff, s1_._data, s1_._len);
// 		offset += s1_._len;
// 	}
// 	$likely (!(ark_is_string_null (s2_) || ark_is_string_empty (s2_))) {
// 		ARK_MEMCPY (buff + offset, s2_._data, s2_._len);
// 		offset += s2_._len;
// 	}
//
// 	while (true) {
// 		ark_string_view sv = va_arg (ss_, ark_string_view);
// 		$likely (!(ark_is_string_null (sv) || ark_is_string_empty (sv))) {
// 			ARK_MEMCPY (buff + offset, sv._data, sv._len);
// 			offset += sv._len;
// 		} else
// 			break;
// 	}
//
// 	return ark_make_pair (cstring, sz, buff, buff_sz);
// }
//
// ARKINTERNAL __decl_overloadable__ ark_string
// vstrconcat (ark_allocator _allocator, ark_string_view s1_, ark_string_view s2_, va_list ss_) {
// 	auto s = __vstrconcat_ (_allocator, s1_, s2_, ss_);
// 	return (ark_string) {
// 		._data = s._data,
// 		._len  = s._len,
// 	};
// }
//
// ARKINTERNAL __decl_overloadable__ ark_bstring vstrconcat (ark_string_view s1_, ark_string_view s2_, va_list ss_) {
// 	auto s = __vstrconcat_ (ARK_LIBC_ALLOCATOR, s1_, s2_, ss_);
// 	return (ark_bstring) {
// 		._data = s._data,
// 		._len  = s._len,
// 	};
// }
//
// ARKINTERNAL __decl_overloadable__ ark_string
// vstrconcat (ark_allocator _allocator, ark_string_view s1_, CString s2_, va_list ss_) {
// 	va_list ss_copy;
// 	va_copy (ss_copy, ss_);
//
// 	sz s2_len  = ARK_STRLEN (s2_);
// 	sz buff_sz = s1_._len + s2_len;
// 	while (true) {
// 		CString s = va_arg (ss_copy, CString);
// 		if (!s) break;
// 		buff_sz += ARK_STRLEN (s);
// 	}
// 	va_end (ss_copy);
//
// 	cstring buff = ark_allocator_calloc (_allocator, buff_sz + 1, 1);
// 	if (!buff) return ark_null_string ();
//
// 	snprintf (buff, buff_sz, ark_strfmt, ark_strarg (s1_));
// 	snprintf (buff, buff_sz, "%.*s", (int32_t)s2_len, s2_);
// 	sz offset = s1_._len;
// 	while (true) {
// 		CString s = va_arg (ss_, CString);
// 		if (s) {
// 			sz _len = ARK_STRLEN (s);
// 			ARK_MEMCPY (buff + offset, s, _len);
// 			offset += _len;
// 		} else
// 			break;
// 	}
//
// 	return (ark_string) {
// 		._allocator = _allocator,
// 		._data		= buff,
// 		._len		= buff_sz,
// 		._capacity	= buff_sz,
// 	};
// }
//
// ARKINTERNAL __decl_overloadable__ ark_string vstrconcat (ark_string_view s1_, CString s2_, va_list ss_) {
// 	return vstrconcat (ARK_LIBC_ALLOCATOR, s1_, s2_, ss_);
// }
//

ARKEXPORT __decl_overloadable__ ark_string_view ark_make_string_view (CString __nonnull__ _cstr, sz _len) {
	$assert_internal (_len <= (sz)strlen (_cstr), "string view specified length overflow source string");
	return (ark_string_view) {
		._data = _cstr,
		._len  = _len,
	};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_make_string_view (CString __nonnull__ _cstr) {
	return (ark_string_view) {
		._data = _cstr,
		._len  = ARK_STRLEN (_cstr),
	};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strlchop (ark_string_view* __nonnull__ _s, sz _n) {
	return strlchop (&_s->_data, &_s->_len, _n);
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strrchop (ark_string_view* __noalias__ _s, sz _n) {
	_n		  = ark_math_min (_s->_len, _n);
	_s->_len -= _n;
	return (ark_string_view) {._data = _s->_data + _s->_len, ._len = _n};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strdchop (ark_string_view* __noalias__ _s, Char _delim) {
	sz		  len = _s->_len;
	Char*	  p	  = ARK_MEMCHR (_s->_data, _delim, len);
	ptrdiff_t pos = p ? (ptrdiff_t)(p - _s->_data) : len;
	_s->_len	  = pos;
	return (ark_string_view) {._data = _s->_data + pos, ._len = len - pos};
}

ARKAPI __decl_overloadable__ ark_string_view ark_strpchop (ark_string_view* __noalias__ _s, ark_string_view _patt) {
	sz offset = 0;
	sz len	  = _s->_len;
	while (offset < len) {
		if (strncmp (_s->_data + offset, _patt._data, _patt._len) == 0) {
			_s->_len = offset;
			return (ark_string_view) {._data = _s->_data + offset + _patt._len, ._len = len - offset - _patt._len};
		}
		offset++;
	}
	return ark_null_string (ark_string_view);
}


ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_string_view* __noalias__ _s) {
	strltrim (expand (_s));
}

ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_string_view* __noalias__ _s) {
	strrtrim (expand (_s));
}

ARKEXPORT __decl_overloadable__ u0 ark_strtrim (ark_string_view* __noalias__ _s) {
	strltrim (expand (_s));
	strrtrim (expand (_s));
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view _haystack, ark_string_view _needle) {
	if (ark_is_string_empty (_haystack) || ark_is_string_empty (_needle)) return nullptr;
	if (_needle._len > _haystack._len) return nullptr;
	Char* ch = nullptr;
	$for (i, _haystack._len - _needle._len + 1) {
		if (ARK_STRNCMP (_haystack._data + i, _needle._data, _needle._len) == 0) {
			ch = _haystack._data + i;
		}
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view _haystack, Char _chr) {
	if (ark_is_string_empty (_haystack)) return nullptr;
	Char* ch = nullptr;
	$foreach (c $in_string (_haystack)) {
		if (*c == _chr) ch = c;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view _haystack, CString __nonnull__ _needle) {
	return ark_strffo (_haystack, ark_make_string_view (_needle));
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view _haystack, ark_string_view _needle) {
	if (ark_is_string_empty (_haystack) || ark_is_string_empty (_needle)) return nullptr;
	if (_needle._len > _haystack._len + 1) return nullptr;
	Char* ch = nullptr;
	$rfor (i, _haystack._len - _needle._len) {
		if (ARK_STRNCMP (_haystack._data + i, _needle._data, _needle._len) == 0) {
			ch = _haystack._data + i;
		}
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view _haystack, Char _chr) {
	if (ark_is_string_empty (_haystack)) return nullptr;
	Char* ch = nullptr;
	$rforeach (c $in_string (_haystack)) {
		if (*c == _chr) ch = c;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view _haystack, CString __nonnull__ _needle) {
	return ark_strffo (_haystack, ark_make_string_view (_needle));
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view _haystack, ark_string_view _needle, sz _n) {
	if (_needle._len > _haystack._len) {
		ARK_WARN ("needle length is greater than haystack length");
		return nullptr;
	}
	Char* ch  = nullptr;
	sz	  occ = 1;
	$for (i, _haystack._len - _needle._len + 1) {
		if (ARK_STRNCMP (_haystack._data, _needle._data, _needle._len) == 0 && occ == _n) {
			ch = _haystack._data + i;
			break;
		}
		occ++;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view _haystack, CString __nonnull__ _needle, sz _n) {
	return ark_strfno (_haystack, ark_make_string_view (_needle), _n);
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view _haystack, Char _chr, sz _n) {
	Char* ch  = nullptr;
	sz	  occ = 1;
	$foreach (c $in_string (_haystack)) {
		if (*c == _chr && occ == _n) ch = c;
		occ++;
	}
	return ch;
}


ARK_END
