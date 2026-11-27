/*
 * @Copyright (c) 2026 Murilo Gonzalez. All Rights Reserved.
 *
 *                          ARKLIB TYPES
 *
 * Some of these aliases are made for datatypes that use concatanetion to create
 * symbols. e.g. ark_darray(const u32 *) would brake when expanded. Therefore
 * type aliases that don't have spaces or non alphanumeric characters are needed.
 *
 * Aliases format:
 *  f32 * -> f32_p.
 *  const* f32 -> F32_p.
 *  const* const f32 -> UF32_P.
 *  unsigned i32 * -> ui32_p.
 *  const unsigned i32 * -> UI32_p.
 *
 * char_p and cstring are both typedefs for char*, distinction is made just
 * for code clarity,
 *
 * Char_p == CString == const char*
 * UChar_p == UCstring == const unsigned char*
 */

#ifndef ARK_INTERNALS_TYPES_H_
#define ARK_INTERNALS_TYPES_H_

#import <__stddef_wchar_t.h>
#import <inttypes.h>
#import <stdint.h>
#import <sys/types.h>

#import "__arklib_attributes_.h"

#if defined(_WIN32) || defined(__CYGWIN__)
typedef wchar_t oschar_t;
	#define ARK_OSSTRING_IS_WIDE 1
	#define ark_osstr(Str_)		 L##Str_
#else
typedef unsigned char oschar_t;
	#define ARK_OSSTRING_IS_WIDE 0
	#define ark_osstr(Str_)		 Str_
#endif

#undef bitint
#define bitint _BitInt

#define __ARK_INT_T_(Length_)  bitint (Length_)
#define __ARK_UINT_T_(Length_) unsigned bitint (Length_)

typedef __ARK_UINT_T_ (1) bit_t;

#define __ARK_BITINT_TYPE_DECLS_                                                                                       \
	__ARK_DECL_BITINT_TYPE_ (2)                                                                                        \
	__ARK_DECL_BITINT_TYPE_ (4)                                                                                        \
	__ARK_DECL_BITINT_TYPE_ (128)

#define __ARK_DECL_BITINT_TYPE_(Length_)                                                                               \
	typedef __ARK_INT_T_ (Length_) i##Length_;                                                                         \
	typedef __ARK_INT_T_ (Length_) * i##Length_##_p;                                                                   \
	typedef __ARK_INT_T_ (Length_)* const i##Length_##_P;                                                              \
	typedef const __ARK_INT_T_ (Length_) I##Length_;                                                                   \
	typedef const __ARK_INT_T_ (Length_) * I##Length_##_p;                                                             \
	typedef const __ARK_INT_T_ (Length_)* const I##Length_##_P;

__ARK_BITINT_TYPE_DECLS_

#undef __ARK_DECL_BITINT_TYPE_

#define __ARK_DECL_BITINT_TYPE_(Length_)                                                                               \
	typedef __ARK_UINT_T_ (Length_) u##Length_;                                                                        \
	typedef __ARK_UINT_T_ (Length_) * u##Length_##_p;                                                                  \
	typedef __ARK_UINT_T_ (Length_)* const u##Length_##_P;                                                             \
	typedef const __ARK_UINT_T_ (Length_) U##Length_;                                                                  \
	typedef const __ARK_UINT_T_ (Length_) * U##Length_##_p;                                                            \
	typedef const __ARK_UINT_T_ (Length_)* const U##Length_##_P;

__ARK_BITINT_TYPE_DECLS_

#undef __ARK_DECL_BITINT_TYPE_

/*
 * C primitive integers types aren't included
 */

#define __ARK_C_PRIMITIVE_TYPES_ALIASES_                                                                               \
	__ARK_TYPE_ALIAS_ (void, u0)                                                                                       \
	__ARK_TYPE_ALIAS_ (const void, U0)                                                                                 \
	__ARK_TYPE_ALIAS_ (float, f32)                                                                                     \
	__ARK_TYPE_ALIAS_ (const float, F32)                                                                               \
	__ARK_TYPE_ALIAS_ (double, f64)                                                                                    \
	__ARK_TYPE_ALIAS_ (const double, F64)                                                                              \
	__ARK_TYPE_ALIAS_ (long double, f128)                                                                              \
	__ARK_TYPE_ALIAS_ (const long double, F128)                                                                        \
	__ARK_TYPE_ALIAS_ (const char, Char)                                                                               \
	__ARK_TYPE_ALIAS_ (signed char, schar)                                                                             \
	__ARK_TYPE_ALIAS_ (const signed char, SChar)                                                                       \
	__ARK_TYPE_ALIAS_ (unsigned char, uchar)                                                                           \
	__ARK_TYPE_ALIAS_ (const unsigned char, UChar)                                                                     \
	__ARK_TYPE_ALIAS_ (char*, cstring)                                                                                 \
	__ARK_TYPE_ALIAS_ (unsigned char*, ucstring)                                                                       \
	__ARK_TYPE_ALIAS_ (const char*, CString)                                                                           \
	__ARK_TYPE_ALIAS_ (const unsigned char*, UCString)                                                                 \
	__ARK_TYPE_ALIAS_ (const wchar_t, WChar_t)                                                                         \
	__ARK_TYPE_ALIAS_ (wchar_t*, wcstring)                                                                             \
	__ARK_TYPE_ALIAS_ (const wchar_t*, WCString)                                                                       \
	__ARK_TYPE_ALIAS_ (oschar_t*, oscstring)                                                                           \
	__ARK_TYPE_ALIAS_ (const oschar_t*, OSCString)

#define __ARK_TYPE_ALIAS_(C_Primitive_Type_, Alias_)                                                                   \
	typedef C_Primitive_Type_		 Alias_;                                                                           \
	typedef C_Primitive_Type_*		 Alias_##_p;                                                                       \
	typedef C_Primitive_Type_* const Alias_##_P;

__ARK_C_PRIMITIVE_TYPES_ALIASES_

#undef __ARK_C_PRIMITIVE_TYPES_ALIASES_

/*
 * `<stdint.h>` type aliases
 */
#define __ARK_STDINT_TYPE_ALIASES_                                                                                     \
	__ARK_STDINT_TYPE_ALIAS_ (8)                                                                                       \
	__ARK_STDINT_TYPE_ALIAS_ (16)                                                                                      \
	__ARK_STDINT_TYPE_ALIAS_ (32)                                                                                      \
	__ARK_STDINT_TYPE_ALIAS_ (64)

#define __ARK_STDINT_TYPE_ALIAS_(Length_)                                                                              \
	typedef int##Length_##_t			   i##Length_;                                                                 \
	typedef int##Length_##_t*			   i##Length_##_p;                                                             \
	typedef int##Length_##_t* const		   i##Length_##_P;                                                             \
	typedef const int##Length_##_t		   I##Length_;                                                                 \
	typedef const int##Length_##_t*		   I##Length_##_p;                                                             \
	typedef const int##Length_##_t* const  I##Length_##_P;                                                             \
	typedef uint##Length_##_t			   u##Length_;                                                                 \
	typedef uint##Length_##_t*			   u##Length_##_p;                                                             \
	typedef uint##Length_##_t* const	   u##Length_##_P;                                                             \
	typedef const uint##Length_##_t		   U##Length_;                                                                 \
	typedef const uint##Length_##_t*	   U##Length_##_p;                                                             \
	typedef const uint##Length_##_t* const U##Length_##_P;

__ARK_STDINT_TYPE_ALIASES_

#undef __ARK_STDINT_TYPE_ALIAS_

typedef ssize_t		  sz;
typedef const ssize_t SZ;
typedef size_t		  usz;
typedef const size_t  USZ;

typedef i64 fault;
typedef u32 flag_t;

#endif /* ARK_INTERNALS_TYPES_H_ */
