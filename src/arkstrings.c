#import <ctype.h>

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


ARKINTERNAL
ark_expect (STRADUP, cstring __nullable__) __stradup_ (
	ark_allocator allocator_, CString __noalias__ cstr_, sz len_, sz cap_
) {
	cstring s_ = ark_allocator_calloc (allocator_, cap_, 1);
	if (!s_) return ark_unexpected (STRADUP, ARK_STRING_OUT_OF_MEMORY);
	ARK_MEMCPY (s_, cstr_, len_);
	return ark_expected (STRADUP, s_);
}

ARKINTERNAL __decl_inline__ u0 __strtolower_ (cstring __noalias__ s_, sz len_) {
	$for (i, len_) {
		s_[i] = tolower ((uchar)s_[i]);
	}
}

ARKINTERNAL __decl_inline__ u0 __strtoupper_ (cstring __noalias__ s_, sz len_) {
	$for (i, len_) {
		s_[i] = toupper ((uchar)s_[i]);
	}
}

ARKINTERNAL __decl_inline__ u0 __strltrim_ (cstring s_, sz* len_) {
	sz i = 0;
	while (i < *len_ && isspace (*s_)) {
		s_++;
		(*len_)--;
		i++;
	}
}

ARKINTERNAL __decl_inline__ u0 __strrtrim_ (cstring s_, sz* len_) {
	sz i = 0;
	while (i < *len_ && isspace (*s_)) {
		s_++;
		(*len_)--;
		i++;
	}
}

ARK_BEGIN_IMPL (ark_string)

static constexpr f64 STRING_GROW_FACTOR = 1.5f;

static constexpr f64 STRING_SHRINK_FACTOR = 0.6f;

static constexpr f64 STRING_SHRINK_THRESHOLD = 0.3;

#define STRGROW(Str_)	((Str_)->_capacity * STRING_GROW_FACTOR)
#define STRSHRINK(Str_) ((Str_)->_capacity * STRING_SHRINK_FACTOR)

ARKEXPORT __decl_overloadable__ ark_expect_string
ark_make_string (ark_allocator allocator_, CString __noalias__ cstr_, sz len_, sz cap_) {
	cstring data = ark_propagate_unexpected (ARK_STRING, __stradup_ (allocator_, cstr_, len_, cap_));
	cap_		 = ark_math_max (cap_, len_ + 1);
	return ark_expected (
		ARK_STRING, (ark_string) {._data = data, ._allocator = allocator_, ._len = len_, ._capacity = cap_}
	);
}

ARKEXPORT u0 ark_destroy_string_fn (ark_string* __noalias__ s_) {
	ark_allocator_dealloc (s_->_allocator, s_->_data);
	*s_ = (ark_string) {};
}

ARKEXPORT fault ark_strreserve (ark_string* __noalias__ s_, sz new_cap_) {
	cstring data = ark_allocator_calloc (s_->_allocator, new_cap_, 1);
	if (!data) ark_unexpected_fault (ARK_STRING_OUT_OF_MEMORY);

	ARK_MEMMOVE (data, s_->_data, ark_math_min (new_cap_, s_->_len));
	ark_allocator_dealloc (s_->_allocator, s_->_data);
	s_->_data	  = data;
	s_->_capacity = new_cap_;
	return ARK_SUCCESS;
}

ARKEXPORT fault ark_strtrunc (ark_string* __noalias__ s_) {
	if (s_->_capacity >= s_->_len + 1) {
		s_->_data[s_->_len] = '\0';
		return ARK_SUCCESS;
	} else {
		return ark_strrappend_back (s_, (Char)'\0');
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
		cstring data	 = $catch_discard (__stradup_ (dest_->_allocator, src_._data, src_._len, src_._len + 1), {
			return nullptr;
		});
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
		cstring data = $catch_discard (__stradup_ (dest_->_allocator, src_, src_len, src_len + 1), { return nullptr; });
		dest_->_data = ARK_STRCPY (data, src_);
		dest_->_capacity = src_len + 1;
		dest_->_len		 = src_len;
		return dest_;
	}
}

ARKEXPORT __decl_overloadable__ ark_string* __nullable__
ark_strncopy (ark_string* __noalias__ dest_, CString __noalias__ src_, sz n_) {
	sz src_len = ARK_STRLEN (src_);
	n_		   = ark_math_min (src_len, n_);
	if (dest_->_capacity >= n_ + 1) {
		ARK_MEMCPY (dest_->_data, src_, n_);
		dest_->_len = n_;
		return dest_;
	} else {
		ark_strreserve (dest_, n_ + 1);
		cstring data	 = $catch_discard (__stradup_ (dest_->_allocator, src_, n_, n_ + 1), { return nullptr; });
		dest_->_data	 = ARK_STRCPY (data, src_);
		dest_->_capacity = n_ + 1;
		dest_->_len		 = n_;
		return dest_;
	}
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ s_, ark_string_view src_) {
	if (s_->_len > s_->_capacity - src_._len) {
		sz needed = ark_math_max (s_->_capacity + src_._len, STRGROW (s_));
		ark_propagate_fault (ark_strreserve (s_, needed));
	}
	ARK_MEMCPY (ark_string_end (*s_), src_._data, src_._len);
	s_->_len += src_._len;
	return ARK_SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ s_, CString __noalias__ src_) {
	sz src_len = ARK_STRLEN (src_);
	if (s_->_len > s_->_capacity - src_len) {
		sz needed = ark_math_max (s_->_capacity + src_len, STRGROW (s_));
		ark_propagate_fault (ark_strreserve (s_, needed));
	}
	ARK_MEMCPY (ark_string_end (*s_), src_, src_len);
	s_->_len += src_len;
	return ARK_SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ s_, Char src_) {
	if (s_->_len > s_->_capacity - 1) {
		ark_propagate_fault (ark_strreserve (s_, STRGROW (s_)));
	}
	s_->_data[s_->_len++] = src_;
	return ARK_SUCCESS;
}


ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ s_, ark_string_view src_) {
	if (s_->_len > s_->_capacity - src_._len) {
		sz needed = ark_math_max (s_->_capacity + src_._len, STRGROW (s_));
		ark_propagate_fault (ark_strreserve (s_, needed));
	}
	ARK_MEMMOVE (s_->_data + src_._len, s_->_data, s_->_len);
	ARK_MEMCPY (s_->_data, src_._data, src_._len);
	s_->_len += src_._len;
	return ARK_SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ s_, CString __noalias__ src_) {
	sz src_len = ARK_STRLEN (src_);
	if (s_->_len > s_->_capacity - src_len) {
		sz needed = ark_math_max (s_->_capacity + src_len, STRGROW (s_));
		ark_propagate_fault (ark_strreserve (s_, needed));
	}
	ARK_MEMMOVE (s_->_data + src_len, s_->_data, s_->_len);
	ARK_MEMCPY (s_->_data, src_, src_len);
	s_->_len += src_len;
	return ARK_SUCCESS;
}

ARKEXPORT __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ s_, Char src_) {
	if (s_->_len > s_->_capacity - 1) {
		ark_propagate_fault (ark_strreserve (s_, STRGROW (s_)));
	}
	ARK_MEMMOVE (s_->_data + 1, s_->_data, s_->_len);
	s_->_data[0] = src_;
	s_->_len++;
	return ARK_SUCCESS;
}

ARKEXPORT u0 ark_strerase_back (ark_string* __noalias__ s_, sz n_) {
	if (!s_->_len) return;
	n_		  = ark_math_min (s_->_len, n_);
	s_->_len -= n_;
	ARK_MEMSET (s_->_data + s_->_len, 0, n_);
}

ARKEXPORT u0 ark_strerase_front (ark_string* __noalias__ s_, sz n_) {
	if (!s_->_len) return;
	n_		  = ark_math_min (s_->_len, n_);
	s_->_len -= n_;
	ARK_MEMSET (s_->_data, 0, n_);
}


ARKEXPORT u0 ark_strtolower (ark_string* __noalias__ s_) {
	return __strtolower_ (s_->_data, s_->_len);
}

ARKEXPORT u0 ark_strtoupper (ark_string* __noalias__ s_) {
	return __strtoupper_ (s_->_data, s_->_len);
}


ARKEXPORT __decl_overloadable__ ark_string_view ark_strlchop (ark_string* __noalias__ s_, sz n_) {
	n_			  = ark_math_min (s_->_len, n_);
	CString data  = s_->_data;
	s_->_data	 += n_;
	s_->_len	 -= n_;
	return (ark_string_view) {._data = data, ._len = n_};
}


ARKEXPORT __decl_overloadable__ ark_string_view ark_strrchop (ark_string* __noalias__ s_, sz n_) {
	n_		  = ark_math_min (s_->_len, n_);
	s_->_len -= n_;
	return (ark_string_view) {._data = s_->_data + s_->_len, ._len = n_};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strdchop (ark_string* __noalias__ s_, char delim_) {
	sz c = 0;
	while (c < s_->_len && s_->_data[c] != delim_) {
		c++;
	}
	s_->_len = c;
}

ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_string* __noalias__ s_) {
	__strltrim_ (s_->_data, &s_->_len);
}

ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_string* __noalias__ s_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0 ark_strtrim (ark_string* __noalias__ s_) { }


ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string haystack_, ark_string needle_) { }

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string haystack_, Char needle_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ Char* ark_strffo (ark_string haystack_, CString __nonnull__ needle_) {
}


ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string haystack_, ark_string needle_) { }

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string haystack_, Char needle_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ Char* ark_strflo (ark_string haystack_, CString __nonnull__ needle_) {
}


ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string haystack_, ark_string needle_, sz nth_) { }

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string haystack_, Char needle_, sz nth_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ Char*
ark_strfno (ark_string haystack_, CString __nonnull__ needle_, sz nth_) { }


ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator allocator_, ark_string s1_, ark_string s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator allocator_, ark_string s1_, ark_string_view s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_allocator allocator_, ark_string s1_, CString __nonnull__ s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (ark_string s1_, ark_string s2_, ...) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strconcat_fn (ark_string s1_, CString __nonnull__ s2_, ...) { }


ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_string
ark_strjoin (ark_allocator allocator_, ark_slice_t (ark_string) strs_, CString sep_) { }

ARKEXPORT __decl_overloadable__ __decl_nodiscard__ ark_bstring
ark_strjoin (ark_slice_t (ark_string) strs_, CString sep_) { }

ARKEXPORT __decl_overloadable__ u0*
ark_strsplit_fn (ark_allocator allocator_, ark_string s_, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0*
ark_strsplit_fn (ark_allocator allocator_, ark_string s_, CString __nonnull__ pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string s_, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string s_, CString __nonnull__ pattern_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0*
ark_strsplit_fn (ark_allocator allocator_, ark_string s_, Char delim_) { }

ARKEXPORT __decl_overloadable__ __decl_flatten__ u0* ark_strsplit_fn (ark_string s_, Char delim_) { }


ARKEXPORT __decl_overloadable__ struct ark_string_pair
ark_strsplit_at (ark_allocator allocator_, ark_string s_, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair
ark_strsplit_at (ark_allocator allocator_, ark_string s_, Char* __noalias__ delim_) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair ark_strsplit_at (ark_string s_, ark_string_view pattern_) { }

ARKEXPORT __decl_overloadable__ struct ark_string_pair ark_strsplit_at (ark_string s_, Char* __noalias__ delim_) { }

ARK_END_IMPL (ark_string)


ARK_BEGIN_IMPL (ark_bstring)

/*
 * INTERNAL API IMPLEMENTATION
 */

/*
 * PUBLIC API IMPLEMENTATION
 */

// ARKEXPORT __decl_overloadable__ ark_bstring ark_make_bstring (CString __noalias__ cstr_, sz len_) {
// 	return (ark_bstring) {
// 		._data = strdup (cstr_),
// 		._len  = len_,
// 	};
// }
//
// ARKEXPORT __decl_overloadable__ ark_bstring ark_make_bstring (CString __noalias__ cstr_) {
// 	return (ark_bstring) {
// 		._data = strdup (cstr_),
// 		._len  = strlen (cstr_),
// 	};
// }
//
// ARKEXPORT u0 ark_destroy_bstring (ark_bstring* s_) {
// 	ark_dealloc (s_->_data);
// 	s_->_len = 0;
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_bstring* __noalias__ s_) {
// 	if (ark_is_string_empty (*s_)) return;
// 	sz i = 0;
// 	while (i < s_->_len && isspace ((uchar)s_->_data[i])) {
// 		i++;
// 	}
// 	$likely (i > 0) {
// 		ARK_MEMMOVE (s_->_data, s_->_data + i, s_->_len - i);
// 		s_->_len -= i;
// 	}
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_bstring* __noalias__ s_) {
// 	if (ark_is_string_empty (*s_)) return;
// 	sz i = 0;
// 	while (i < s_->_len && isspace ((uchar)s_->_data[i])) {
// 		i++;
// 	}
// 	s_->_len -= i;
// }
//
// ARKEXPORT __decl_overloadable__ u0 ark_strtrim (ark_bstring* __noalias__ s_) {
// 	ark_strltrim (s_);
// 	ark_strrtrim (s_);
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
// 	ark_allocator allocator_, ark_string_view s1_, ark_string_view s2_, va_list ss_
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
// 	cstring buff = ark_allocator_calloc (allocator_, buff_sz, 1);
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
// vstrconcat (ark_allocator allocator_, ark_string_view s1_, ark_string_view s2_, va_list ss_) {
// 	auto s = __vstrconcat_ (allocator_, s1_, s2_, ss_);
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
// vstrconcat (ark_allocator allocator_, ark_string_view s1_, CString s2_, va_list ss_) {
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
// 	cstring buff = ark_allocator_calloc (allocator_, buff_sz + 1, 1);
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
// 		._allocator = allocator_,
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
ARKEXPORT __decl_overloadable__ ark_string_view ark_make_string_view (CString __nonnull__ cstr_) {
	return (ark_string_view) {
		._data = cstr_,
		._len  = ARK_STRLEN (cstr_),
	};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_make_string_view (CString __nonnull__ cstr_, sz _len) {
	return (ark_string_view) {
		._data = cstr_,
		._len  = _len,
	};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strlchop (ark_string_view* __noalias__ s_, sz n_) {
	n_			  = ark_math_min (s_->_len, n_);
	CString data  = s_->_data;
	s_->_data	 += n_;
	s_->_len	 -= n_;
	return (ark_string_view) {._data = data, ._len = n_};
}

ARKEXPORT __decl_overloadable__ ark_string_view ark_strrchop (ark_string_view* __noalias__ s_, sz n_) {
	n_		  = ark_math_min (s_->_len, n_);
	s_->_len -= n_;
	return (ark_string_view) {._data = s_->_data + s_->_len, ._len = n_};
}

ARKEXPORT __decl_overloadable__ u0 ark_strltrim (ark_string_view* __noalias__ s_) {
	if (ark_is_string_empty (*s_)) return;
	sz i = 0;
	while (i < s_->_len && isspace ((uchar)s_->_data[i])) {
		i++;
	}
	s_->_data += i;
	s_->_len  -= i;
}

ARKEXPORT __decl_overloadable__ u0 ark_strrtrim (ark_string_view* __noalias__ s_) {
	if (ark_is_string_empty (*s_)) return;
	sz i = 0;
	while (i < s_->_len && isspace ((uchar)s_->_data[i])) {
		i++;
	}
	s_->_len -= i;
}

ARKEXPORT __decl_overloadable__ u0 ark_strtrim (ark_string_view* __noalias__ s_) {
	ark_strltrim (s_);
	ark_strrtrim (s_);
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view haystack_, ark_string_view needle_) {
	if (ark_is_string_empty (haystack_) || ark_is_string_empty (needle_)) return nullptr;
	if (needle_._len > haystack_._len) return nullptr;
	Char* ch = nullptr;
	$for (i, haystack_._len - needle_._len + 1) {
		if (ARK_STRNCMP (haystack_._data + i, needle_._data, needle_._len) == 0) {
			ch = haystack_._data + i;
		}
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view haystack_, Char chr_) {
	if (ark_is_string_empty (haystack_)) return nullptr;
	Char* ch = nullptr;
	$foreach (c $in_string (haystack_)) {
		if (*c == chr_) ch = c;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strffo (ark_string_view haystack_, CString __nonnull__ needle_) {
	return ark_strffo (haystack_, ark_make_string_view (needle_));
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view haystack_, ark_string_view needle_) {
	if (ark_is_string_empty (haystack_) || ark_is_string_empty (needle_)) return nullptr;
	if (needle_._len > haystack_._len + 1) return nullptr;
	Char* ch = nullptr;
	$rfor (i, haystack_._len - needle_._len) {
		if (ARK_STRNCMP (haystack_._data + i, needle_._data, needle_._len) == 0) {
			ch = haystack_._data + i;
		}
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view haystack_, Char chr_) {
	if (ark_is_string_empty (haystack_)) return nullptr;
	Char* ch = nullptr;
	$rforeach (c $in_string (haystack_)) {
		if (*c == chr_) ch = c;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strflo (ark_string_view haystack_, CString __nonnull__ needle_) {
	return ark_strffo (haystack_, ark_make_string_view (needle_));
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view haystack_, ark_string_view needle_, sz n_) {
	if (needle_._len > haystack_._len) {
		ARK_WARN ("needle length is greater than haystack length");
		return nullptr;
	}
	Char* ch  = nullptr;
	sz	  occ = 1;
	$for (i, haystack_._len - needle_._len + 1) {
		if (ARK_STRNCMP (haystack_._data, needle_._data, needle_._len) == 0 && occ == n_) {
			ch = haystack_._data + i;
			break;
		}
		occ++;
	}
	return ch;
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view haystack_, CString __nonnull__ needle_, sz n_) {
	return ark_strfno (haystack_, ark_make_string_view (needle_), n_);
}

ARKEXPORT __decl_overloadable__ Char* ark_strfno (ark_string_view haystack_, Char chr_, sz n_) {
	Char* ch  = nullptr;
	sz	  occ = 1;
	$foreach (c $in_string (haystack_)) {
		if (*c == chr_ && occ == n_) ch = c;
		occ++;
	}
	return ch;
}
//
//
// ARKEXPORT __decl_overloadable__ ark_string ark_strtolower (ark_allocator allocator_, ark_string_view sv_) {
// 	if (ARK_UNLIKELY (sv_._len > STRTOUPPER_BUFFER_CAPACITY)) return ark_strtoupper_big_string (allocator_, sv_);
// 	ark_class_array (char, STRTOUPPER_BUFFER_CAPACITY, buffer);
// 	$for (i, sv_._len) {
// 		ark_array_set (buffer, i, (char)tolower ((uchar)sv_._data[i]));
// 	}
// 	ark_array_set (buffer, sv_._len, (char)'\0');
// 	return ark_make_string (allocator_, buffer->_data, sv_._len);
// }
//
// ARKEXPORT __decl_overloadable__ ark_bstring ark_strtoupper (ark_string_view sv_) {
// 	if (ARK_UNLIKELY (sv_._len > STRTOUPPER_BUFFER_CAPACITY)) return ark_strtoupper_big_string (sv_);
// 	ark_class_array (char, STRTOUPPER_BUFFER_CAPACITY, buffer);
// 	$for (i, sv_._len) {
// 		ark_array_set (buffer, i, (char)toupper ((uchar)sv_._data[i]));
// 	}
// 	ark_array_set (buffer, sv_._len, (char)'\0');
// 	return ark_make_bstring (buffer->_data, sv_._len);
// }
//
// ARKEXPORT __decl_overloadable__ ark_string
// ark_strconcat_fn (ark_allocator allocator_, ark_string_view s1_, ark_string_view s2_, ...) {
// 	va_list ss;
// 	va_start (ss);
// 	defer va_end (ss);
// 	return vstrconcat (allocator_, s1_, s2_, ss);
// }
//
// ARKEXPORT __decl_overloadable__ ark_string
// ark_strconcat_fn (ark_allocator allocator_, ark_string_view s1_, CString s2_, ...) {
// 	va_list ss;
// 	va_start (ss);
// 	defer va_end (ss);
// 	return vstrconcat (allocator_, s1_, s2_, ss);
// }
//
// ARKEXPORT __decl_overloadable__ ark_string ark_strconcat_fn (ark_string_view s1_, ark_string_view s2_, ...) {
// 	va_list ss;
// 	va_start (ss);
// 	defer va_end (ss);
// 	return vstrconcat (s1_, s2_, ss);
// }
//
// ARKEXPORT __decl_overloadable__ ark_string ark_strconcat_fn (ark_string_view s1_, CString s2_, ...) {
// 	va_list ss;
// 	va_start (ss);
// 	defer va_end (ss);
// 	return vstrconcat (s1_, s2_, ss);
// }
//
// ARK_END_IMPL (ark_string_view)


ARK_END
