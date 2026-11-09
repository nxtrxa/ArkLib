/*
 * @Copyright (c) 2026 Murilo Gonzalez. All Rights Reserved.
 *
 *                          ARKLIB STRING
 *
 */

#ifndef ARKLIB_CORE_STRING_H_
#define ARKLIB_CORE_STRING_H_

#import "interfaces/arkstring_interface.h"
#import "std/arkstd_string.h"

ARK_BEGIN

ARK_CLASS (ark_string) {
	sz			  _capacity;
	sz			  _len; /* excludes null terminator */
	cstring _data __attr_counted_by__ (_capacity);
	ark_allocator _allocator;
};

ARK_CLASS (ark_bstring);
ARK_CLASS (ark_string_view);

typedef ark_expect (ARK_STRING, ark_string) ark_expect_string;

ark_faultdefs (ARK_STRING_SIZE_OVERFLOW, ARK_STRING_OUT_OF_MEMORY);

#define ark_class_string(Str, FaultHandler, ...)                                                                       \
	__attr_cleanup__ (ark_destroy_string_fn)                                                                           \
		ark_string S = $catch (ark_make_string (__VA_ARGS__), __fobj_, FaultHandler (__fobj_))

#define ark_class_string_unwrap(S, ...)                                                                                \
	__attr_cleanup__ (ark_destroy_string_fn) ark_string S = ark_make_string (__VA_ARGS__).unwrap

#define ark_destroy_string(...)		   ark_pp_foreach (__ark__destroy_string_, __VA_ARGS__)
#define __ark__destroy_string_(StrPtr) ark_destroy_string_fn (StrPtr);

#define ark_string_from(...) ark_pp_concat (ark_string_from_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_string_from_1(S) ark_make_string ((S)._data, (S)._len)

#define ark_string_from_2(Allocator, S) ark_make_string ((Allocator), (S)._data, (S)._len)

#define ark_string_from_3(Allocator, S, Cap) ark_make_string ((Allocator), (S)._data, (S)._len, Cap)

#define _ark_null_string()                                                                                             \
	((ark_string) {                                                                                                    \
		._data = nullptr,                                                                                              \
	})


ARKAPI __decl_overloadable__ ark_expect_string
ark_make_string (ark_allocator allocator_, CString __noalias__ cstr_, sz len_, sz cap_);

__decl_static_inline__ __decl_overloadable__ ark_expect_string
ark_make_string (ark_allocator allocator_, CString __noalias__ cstr_, sz len_) {
	return ark_make_string (allocator_, cstr_, len_, arkstd_string_init_capacity ());
}

__decl_static_inline__ __decl_overloadable__ ark_expect_string
ark_make_string (CString __noalias__ cstr_, sz len_, sz cap_) {
	return ark_make_string (arkstd_string_allocator (), cstr_, len_, cap_);
}

__decl_static_inline__ __decl_overloadable__ ark_expect_string
ark_make_string (ark_allocator allocator_, CString __noalias__ cstr_) {
	return ark_make_string (allocator_, cstr_, ARK_STRLEN (cstr_), arkstd_string_init_capacity ());
}

__decl_static_inline__ __decl_overloadable__ ark_expect_string ark_make_string (CString __noalias__ cstr_, sz len_) {
	return ark_make_string (arkstd_string_allocator (), cstr_, len_, arkstd_string_init_capacity ());
}

__decl_static_inline__ __decl_overloadable__ ark_expect_string ark_make_string (CString __noalias__ cstr_) {
	return ark_make_string (arkstd_string_allocator (), cstr_, ARK_STRLEN (cstr_), arkstd_string_init_capacity ());
}

ARKAPI u0 ark_destroy_string_fn (ark_string* __noalias__ str_);

__decl_static_inline__ u0 ark_string_cleanup (ark_string* str_) {
	return ark_destroy_string_fn (str_);
}

ARKAPI fault ark_strreserve (ark_string* __noalias__ str_, sz new_cap_);

/**
 *  @name  ark_strtrunc
 *  @kind  function
 *  @brief null terminate STR.
 *
 *  @param STR : string to be null terminated
 **/
ARKAPI fault ark_strtrunc (ark_string* __noalias__ str_);

/**
 *  @name  ark_strcopy
 *  @kind  function
 *  @brief copy SRC to DEST. Copy is non destructive, meaning at most lenghtof(SRC) characters will be touched in DEST.
 *
 *  @overload ark_strcopy(ark_string* dest_, ark_string_view src_)
 *  @overload ark_strcopy(ark_string* dest_, CString src_)
 *
 *  @param DEST : destination string
 *  @param SRC  : string to be copied
 *
 *  @return pointer to new copied string
 **/
ARKAPI __decl_overloadable__ __decl_flatten__ ark_string* __nullable__
ark_strcopy (ark_string* __noalias__ dest_, ark_string_view src_);

ARKAPI __decl_overloadable__ __decl_flatten__ ark_string* __nullable__
ark_strcopy (ark_string* __noalias__ dest_, CString __noalias__ src_);

/**
 *  @name  ark_strncopy
 *  @kind  function
 *  @brief copy, at most, N characters from SRC to DEST.
 *
 *  @param DEST : destination string
 *  @param SRC  : string to be copied
 *
 *  @return pointer to new copied string
 **/
ARKAPI __decl_overloadable__ ark_string* __nullable__
ark_strncopy (ark_string* __noalias__ dest_, CString __noalias__ src_, sz n_);

ARKAPI __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ str_, ark_string_view src_);

ARKAPI __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ str_, CString __noalias__ src_);

ARKAPI __decl_overloadable__ fault ark_strrappend_back (ark_string* __noalias__ str_, Char src_);

ARKAPI __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ str_, ark_string_view src_);

ARKAPI __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ str_, CString __noalias__ src_);

ARKAPI __decl_overloadable__ fault ark_strrappend_front (ark_string* __noalias__ str_, Char src_);

ARKAPI u0 ark_strerase_back (ark_string* __noalias__ str_, sz n_);

ARKAPI u0 ark_strerase_front (ark_string* __noalias__ str_, sz n_);

ARKAPI u0 ark_strtolower (ark_string* __noalias__ str_);

ARKAPI u0 ark_strtoupper (ark_string* __noalias__ str_);


ARK_UTF8_STRING_INTERFACE_DECLS (ark_string)

#undef ARK_EXPECT_CONTEXT /* ARK_STRING */

ARK_END

#endif /* ARKLIB_CORE_STRING_H_ */
