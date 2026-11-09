#ifndef ARKLIB_INTERFACES_STRING_H_
#define ARKLIB_INTERFACES_STRING_H_

/*------------------------------------------------------------------------------
 * Mutable -> can modify size in memory.
 *
 * Name                 Owned   Mutable  Null terminated  Specialized allocator
 *
 * ark_string           Yes     Yes      No               Yes
 * ark_bstring          Yes     No       No               No
 * ark_zstring          Yes     Yes      Yes              Yes
 * ark_wstring          Yes     Yes      No               Yes
 * ark_wbstring         Yes     No       No               No
 * ark_wzstring         Yes     Yes      Yes              Yes
 * ark_osstring         Yes     Yes      No               Yes
 * ark_string_view      No      No       No               No
 * ark_wstring_view     No      No       No               No
------------------------------------------------------------------------------*/

#import "collections/arkdarray.h"
#import "collections/arkslice.h"
#import "math/arkpair.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	#define string				  ark_string
	#define zstring				  ark_zstring
	#define wstring				  ark_wstring
	#define sstring				  ark_sstring
	#define bstring				  ark_bstring
	#define string_view			  ark_string_view
	#define zstring_view		  ark_zstring_view
	#define wstring_view		  ark_wstring_view
	#define osstring			  ark_osstring
	#define strfmt				  ark_strfmt
	#define strarg				  ark_strarg
	#define to_string_view		  ark_to_string_view
	#define is_string_null		  ark_is_string_null
	#define is_string_empty		  ark_is_string_empty
	#define is_string_initialized ark_is_string_initialized
	#define null_string			  ark_null_string
	#define string_front		  ark_string_front
	#define string_back			  ark_string_back
	#define string_begin		  ark_string_begin
	#define string_end			  ark_string_end
	#define string_at			  ark_string_at
	#define string_ref			  ark_string_ref
	#define strcomp				  ark_strcomp
	#define strncomp			  ark_strncomp
	#define strlchop			  ark_strlchop
	#define strrchop			  ark_strrchop
	#define strltrim			  ark_strltrim
	#define strrtrim			  ark_strrtrim
	#define strffo				  ark_strffo
	#define strflo				  ark_strflo
	#define strfno				  ark_strfno
	#define strconcat			  ark_strconcat
	#define strjoin				  ark_strjoin
	#define strsplit			  ark_strsplit
	#define strsplit_at			  ark_strsplit_at
#endif

#define ark_strfmt		"%.*s"
#define ark_strarg(Str) (int)(Str)._len, (Str)._data

#define ark_is_string_null(Str)		   (!(Str)._data || *(Str)._data == '\0')
#define ark_is_string_empty(Str)	   ((Str)._len == 0)
#define ark_is_string_initialized(Str) (!ark_is_string_null (Str) && !ark_is_string_empty (Str))

#define ark_null_string(StrType)                                                                                       \
	((StrType) {                                                                                                       \
		._data = nullptr,                                                                                              \
	})

#define ark_string_front(Str) (Str)._data[0]
#define ark_string_back(Str)  (Str)._data[(Str)._len ? (Str)._len - 1 : 0]

#define ark_string_begin(Str) (Str)._data
#define ark_string_end(Str)	  ((Str)._data + (Str)._len)

#define $in_string(Str)	  ARK_DEF_IN_MACRO ((Str), ark_string)
#define $from_string(Str) ARK_DEF_FROM_MACRO ((Str), ark_string)


#define ark_string_at(Str, Idx)                                                                                        \
	({                                                                                                                 \
		sz __idx_ = (Idx);                                                                                             \
		$assert (__idx_ < (Str)._len && "ark_string_at: index overflows string length");                               \
		(Str)._data[__idx_];                                                                                           \
	})

#define ark_string_ref(Str, Idx)                                                                                       \
	({                                                                                                                 \
		sz __idx_ = (Idx);                                                                                             \
		$assert (__idx_ < (Str)._len && "ark_string_ref: index overflows string length");                              \
		(Str)._data + __idx_;                                                                                          \
	})

#define ark_strcomp(S1, S2)                                                                                            \
	({                                                                                                                 \
		bool __cmp_ = false;                                                                                           \
		if (ark_is_string_null (S1) || ark_is_string_null (S2)) {                                                      \
			__cmp_ = (ark_is_string_null (S1) && ark_is_string_null (S2));                                             \
		} else {                                                                                                       \
			__cmp_ = (S1._len == S2._len && ARK_MEMCMP (S1._data, S2._data, S1._len) == 0);                            \
		}                                                                                                              \
		__cmp_;                                                                                                        \
	})

#define ark_strncomp(S1, S2, N)                                                                                        \
	({                                                                                                                 \
		bool __cmp_ = false;                                                                                           \
		if (ark_is_string_null (S1) || ark_is_string_null (S2)) {                                                      \
			__cmp_ = (ark_is_string_null (S1) && ark_is_string_null (S2));                                             \
		} else {                                                                                                       \
			__cmp_ = (ARK_MEMCMP (S1._data, S2._data, N) == 0);                                                        \
		}                                                                                                              \
		__cmp_;                                                                                                        \
	})

#define ark_strsplit(...) (ark_darray_t (ark_bstring)) (ark_strsplit_fn (__VA_ARGS__))

#define ARK_STRING_TYPES                                                                                               \
	ARK_STRING_TYPE (ark_string)                                                                                       \
	ARK_STRING_TYPE (ark_osstring)                                                                                     \
	ARK_STRING_TYPE (ark_zstring)                                                                                      \
	ARK_STRING_TYPE (ark_wstring)                                                                                      \
	ARK_STRING_TYPE (ark_bstring)                                                                                      \
	ARK_STRING_TYPE (ark_string_view)                                                                                  \
	ARK_STRING_TYPE (ark_wstring_view)                                                                                 \
	ARK_STRING_TYPE (ark_osstring_view)

#define ARK_STRING_TYPE(StrType) ARK_CLASS (StrType);
ARK_STRING_TYPES
#undef ARK_STRING_TYPE

/*
 * interface implementation for utf8 strings
 */

#define ARK_UTF8_STRING_INTERFACE_DECLS(StrType)                                                                       \
	ARK_UTF8_STRING_TYPEDECLS (StrType)                                                                                \
	ARK_UTF8_STRING_FUNCTIONS_PROTOTYPES (StrType)

#define ARK_UTF8_STRING_TYPEDECLS(StrType)                                                                             \
	ark_pair (StrType);                                                                                                \
	ark_slice (StrType);


#define ARK_UTF8_STRING_FUNCTIONS_PROTOTYPES(StrType)                                                                  \
	ARK_STRLCHOP_PROT (StrType)                                                                                        \
	ARK_STRRCHOP_PROT (StrType)                                                                                        \
	ARK_STRDCHOP_PROT (StrType)                                                                                        \
	ARK_STRLTRIM_PROT (StrType)                                                                                        \
	ARK_STRRTRIM_PROT (StrType)                                                                                        \
	ARK_STRTRIM_PROT (StrType)                                                                                         \
	ARK_STRFFO_PROT (StrType)                                                                                          \
	ARK_STRFLO_PROT (StrType)                                                                                          \
	ARK_STRFNO_PROT (StrType)                                                                                          \
	ARK_STRCONCAT_PROT (StrType)                                                                                       \
	ARK_STRJOIN_PROT (StrType)                                                                                         \
	ARK_STRSPLIT_PROT (StrType)                                                                                        \
	ARK_STRSPLIT_AT_PROT (StrType)

#define ARK_STRLCHOP_PROT(StrType)                                                                                     \
	ARKAPI __decl_overloadable__ ark_string_view ark_strlchop (StrType* __noalias__ s_, sz n_);

#define ARK_STRRCHOP_PROT(StrType)                                                                                     \
	ARKAPI __decl_overloadable__ ark_string_view ark_strrchop (StrType* __noalias__ s_, sz n_);

#define ARK_STRDCHOP_PROT(StrType)                                                                                     \
	ARKAPI __decl_overloadable__ ark_string_view ark_strdchop (StrType* __noalias__ s_, char delim_);

#define ARK_STRLTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_strltrim (StrType* __noalias__ s_);

#define ARK_STRRTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_strrtrim (StrType* __noalias__ s_);

#define ARK_STRTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_strtrim (StrType* __noalias__ s_);

#define ARK_STRFFO_PROT(StrType)                                                                                       \
	ARKAPI __decl_overloadable__ Char* ark_strffo (StrType haystack_, StrType needle_);                                \
	ARKAPI __decl_overloadable__ Char* ark_strffo (StrType haystack_, Char needle_);                                   \
	ARKAPI __decl_overloadable__ Char* ark_strffo (StrType haystack_, CString __nonnull__ needle_);

#define ARK_STRFLO_PROT(StrType)                                                                                       \
	ARKAPI __decl_overloadable__ Char* ark_strflo (StrType haystack_, StrType needle_);                                \
	ARKAPI __decl_overloadable__ Char* ark_strflo (StrType haystack_, Char needle_);                                   \
	ARKAPI __decl_overloadable__ Char* ark_strflo (StrType haystack_, CString __nonnull__ needle_);

#define ARK_STRFNO_PROT(StrType)                                                                                       \
	ARKAPI __decl_overloadable__ Char* ark_strfno (StrType haystack_, StrType needle_, sz nth_);                       \
	ARKAPI __decl_overloadable__ Char* ark_strfno (StrType haystack_, Char needle_, sz nth_);                          \
	ARKAPI __decl_overloadable__ Char* ark_strfno (StrType haystack_, CString __nonnull__ needle_, sz nth_);

#define ARK_STRCONCAT_PROT(StrType)                                                                                    \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (                                      \
		ark_allocator allocator_, StrType s1_, StrType s2_, ...                                                        \
	);                                                                                                                 \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (                                      \
		ark_allocator allocator_, StrType s1_, ark_string_view s2_, ...                                                \
	);                                                                                                                 \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (                                      \
		ark_allocator allocator_, StrType s1_, CString __nonnull__ s2_, ...                                            \
	);                                                                                                                 \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (StrType s1_, StrType s2_, ...);       \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strconcat_fn (                                      \
		StrType s1_, CString __nonnull__ s2_, ...                                                                      \
	);

#define ARK_STRJOIN_PROT(StrType)                                                                                      \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_string ark_strjoin (                                           \
		ark_allocator allocator_, ark_slice_t (StrType) strs_, CString sep_                                            \
	) __attr_noexcept__;                                                                                               \
	ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_bstring ark_strjoin (                                          \
		ark_slice_t (StrType) strs_, CString sep_                                                                      \
	) __attr_noexcept__;

/*
 * Return a pointer to a dynamic array of ark_bstrings or nullptr
 */
#define ARK_STRSPLIT_PROT(StrType)                                                                                     \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (ark_allocator allocator_, StrType s_, ark_string_view pattern_); \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (                                                                 \
		ark_allocator allocator_, StrType s_, CString __nonnull__ pattern_                                             \
	);                                                                                                                 \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (StrType s_, ark_string_view pattern_);                           \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (StrType s_, CString __nonnull__ pattern_);                       \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (ark_allocator allocator_, StrType s_, Char delim_);              \
	ARKAPI __decl_overloadable__ u0* ark_strsplit_fn (StrType s_, Char delim_);

#define ARK_STRSPLIT_AT_PROT(StrType)                                                                                  \
	ARKAPI __decl_overloadable__ ark_pair_t (StrType)                                                                  \
		ark_strsplit_at (ark_allocator allocator_, StrType s_, ark_string_view pattern_);                              \
	ARKAPI __decl_overloadable__ ark_pair_t (StrType)                                                                  \
		ark_strsplit_at (ark_allocator allocator_, StrType s_, Char* __noalias__ delim_);                              \
	ARKAPI __decl_overloadable__ ark_pair_t (StrType) ark_strsplit_at (StrType s_, ark_string_view pattern_);          \
	ARKAPI __decl_overloadable__ ark_pair_t (StrType) ark_strsplit_at (StrType s_, Char* __noalias__ delim_);

/*
 * interface implementation for wide strings
 */

#define ARK_WIDE_STRING_INTERFACE_PROTOTYPES(StrType) ARK_WIDE_STRING_FUNCTIONS_PROTOTYPES (StrType)

#define ARK_WIDE_STRING_FUNCTIONS_PROTOTYPES(StrType)                                                                  \
	ARK_WSTRLCHOP_PROT (StrType)                                                                                       \
	ARK_WSTRRCHOP_PROT (StrType)                                                                                       \
	ARK_WSTRLTRIM_PROT (StrType)                                                                                       \
	ARK_WSTRRTRIM_PROT (StrType)                                                                                       \
	ARK_WSTRTRIM_PROT (StrType)                                                                                        \
	ARK_WSTRFFO_PROT (StrType)                                                                                         \
	ARK_WSTRFLO_PROT (StrType)

#define ARK_WSTRLCHOP_PROT(StrType)                                                                                    \
	ARKAPI __decl_overloadable__ char ark_wstrlchop (StrType* __noalias__ s_, sz n_);                                  \
	ARKAPI __decl_overloadable__ char ark_wstrlchop (StrType* __noalias__ s_);

#define ARK_WSTRRCHOP_PROT(StrType)                                                                                    \
	ARKAPI __decl_overloadable__ char ark_wstrrchop (StrType* __noalias__ s_, sz n_);                                  \
	ARKAPI __decl_overloadable__ char ark_wstrrchop (StrType* __noalias__ s_);

#define ARK_WSTRLTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_wstrltrim (StrType* __noalias__ s_);

#define ARK_WSTRRTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_wstrrtrim (StrType* __noalias__ s_);

#define ARK_WSTRTRIM_PROT(StrType) ARKAPI __decl_overloadable__ u0 ark_wstrtrim (StrType* __noalias__ s_);

#define ARK_WSTRFFO_PROT(StrType)                                                                                      \
	ARKAPI __decl_overloadable__ char* ark_wstrffo (StrType haystack_, StrType needdle_);                              \
	ARKAPI __decl_overloadable__ char* ark_wstrffo (StrType haystack_, WCString __noalias__ needdle_);

#define ARK_WSTRFLO_PROT(StrType)                                                                                      \
	ARKAPI __decl_overloadable__ char* ark_wstrflo (StrType haystack_, StrType needdle_);                              \
	ARKAPI __decl_overloadable__ char* ark_wstrflo (StrType haystack_, WCString __noalias__ needdle_);

#define ARK_WSTRFNO_PROT(StrType)                                                                                      \
	ARKAPI __decl_overloadable__ char* ark_wstrfno (StrType haystack_, StrType needdle_, sz nth_);                     \
	ARKAPI __decl_overloadable__ char* ark_wstrfno (StrType haystack_, WCString __noalias__ needdle_, sz nth_);

#define ARK_WSTRCONCAT_PROT(StrType)                                                                                   \
	ARKAPI __decl_overloadable__ ark_wstring ark_wstrconcat (ark_allocator allocator_, StrType s1_, StrType s2_, ...); \
	ARKAPI __decl_overloadable__ ark_wstring ark_wstrconcat (                                                          \
		ark_allocator allocator_, StrType s1_, WCString s2_, ...                                                       \
	);                                                                                                                 \
	ARKAPI __decl_overloadable__ ark_wstring ark_wstrconcat (StrType s1_, StrType s2_, ...);                           \
	ARKAPI __decl_overloadable__ ark_wstring ark_wstrconcat (StrType s1_, WCString s2_, ...);

#define ARK_WSTRSPLIT_PROT(StrType)                                                                                    \
	ARKAPI __decl_overloadable__ u0* ark_wstrsplit (StrType s_, ark_wstring_view pattern_);                            \
	ARKAPI __decl_overloadable__ u0* ark_wstrsplit (StrType s_, Char delim_);

#define ARK_WSTRSPLIT_AT_PROT(StrType) ARKAPI ark_pair_t (ark_wbstring) ark_wstrsplit_at (StrType s_, Char* delim_);

#define ARK_BEGIN_IMPL(StrType)
#define ARK_END_IMPL(StrType)

/*
 *  Stole from Tsoding that stole from JB that stole from another guy.
 *  But modified to follow RFC 3629. Excluding 5 and 6 size characters
 *  and stray continuation bytes are zeroed.
 */
// clang-format off
static const u8 ark_bytes_for_utf8[256] = {
	/* 0x00-0x7F: ASCII */
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	/* 0x80-0xBF: stray continuation bytes, invalid as a lead */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	/* 0xC0-0xDF: 0xC0/0xC1 are overlong, 0xC2-0xDF are 2-byte leads */
	0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	/* 0xE0-0xEF: 3-byte leads */
	3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
	/* 0xF0-0xF4: 4-byte leads, 0xF5-0xFF invalid (> U+10FFFF) */
	4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// clang-format on

/**
 *  @name ark_utf8_strlen
 *  @kind function
 *  @brief counts code points in S[0, LEN).

 *  @param S                  : C raw string
 *  @param LEN                : size of S in bytes
 *  @param INVALID <nullable> : stores the count of bad sequences
 *
 *  @notes: each ill-formed subsequence (stray continuation byte, invalid lead, truncated or malformed sequence,
 *          overlong forn, surrogate, > U+10FFFF) counts as ONE code point, the same as replacing it with U+FFFD.
 **/
__decl_static_inline__ sz ark_utf8_strlen (CString s_, sz len_, sz* __nullable__ invalid_) __attr_noexcept__ {
	sz i = 0, n = 0, ill = 0;

	while (i < len_) {
		u8 b	= (u8)s_[i];
		sz need = ark_bytes_for_utf8[b];
		n++;

		if (need == 1) {
			i++;
			continue;
		}
		if (need == 0) {
			i++;
			ill++;
			continue;
		}

		// Allowed range of the first continuation byte depends on the lead.
		u8 lo = 0x80, hi = 0xBF;
		switch (b) {
			case 0xE0:
				lo = 0xA0;
				break; // reject overlong 3-byte
			case 0xED:
				hi = 0x9F;
				break; // reject surrogates
			case 0xF0:
				lo = 0x90;
				break; // reject overlong 4-byte
			case 0xF4:
				hi = 0x8F;
				break; // reject > U+10FFFF
			default:
				break;
		}

		sz j = 1;
		for (; j < need; ++j) {
			if (i + j >= len_) break;
			u8 c = (u8)s_[i + j];
			if (c < lo || c > hi) break;
			lo = 0x80;
			hi = 0xBF;
		}
		if (j < need) ill++;
		i += j;
	}
	if (invalid_) *invalid_ = ill;
	return n;
}

ARK_END

#endif /* ARKLIB_INTERFACES_STRING_H_ */
