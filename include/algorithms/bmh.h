/*
 * Boyer-Moore-Horspool (BMH) algorithm.
 */
#ifndef ARKLIB_BMH_H_
#define ARKLIB_BMH_H_

#import "core/arkstring_view.h"


ARK_BEGIN

#define ark_regx_indexes(...) ark_pp_concat (ark_regx_indexes_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_regx_indexes_3(Haystack_, Pattern_, Occs)                                                                  \
	ark_regx_indexes (                                                                                                 \
		$if ($is_struct (Haystack_), ark_string_view_from (Haystack_), Haystack_),                                     \
		$if ($is_struct (Pattern_), ark_string_view_from (Pattern_), Pattern_),                                        \
		Occs                                                                                                           \
	)

#define ark_regx_indexes_4(Allocator_, Haystack_, Pattern_, Occs)                                                      \
	ark_regx_indexes (                                                                                                 \
		(Allocator_),                                                                                                  \
		$if ($is_struct (Haystack_), ark_string_view_from (Haystack_), Haystack_),                                     \
		$if ($is_struct (Pattern_), ark_string_view_from (Pattern_), Pattern_),                                        \
		Occs                                                                                                           \
	)

ark_faultdefs (ARK_BMH_INVALID_PATTERN, ARK_BMH_ZERO_OCCURENCES);

typedef ark_darray (u32) ark_bmh_offsets;

typedef ark_expect (ARKBMH, ark_bmh_offsets) ark_expect_offsets;

ARKAPI __decl_overloadable__ ark_expect_offsets ark_regx_indexes_fn (
	ark_allocator allocator_, ark_string_view haystack_, ark_string_view pattern_, u32* __noalias__ occs_
) __attr_noexcept__;

__decl_overloadable__ __decl_flatten__ __decl_static_inline__ ark_expect_offsets
ark_regx_indexes_fn (ark_string_view haystack_, ark_string_view pattern_, u32* __noalias__ occs_) __attr_noexcept__ {
	return ark_regx_indexes_fn (arkstd_allocator (), haystack_, pattern_, occs_);
}

ARK_END

#endif /* ARKLIB_BMH_H_ */
