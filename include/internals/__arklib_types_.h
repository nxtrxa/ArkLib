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
	#define ark_osstr(Str_) L##Str_
#else
typedef char oschar_t;
	#define ark_osstr(Str_) Str_
#endif

#define bitint _BitInt

#define ___ARK_INT_T__(Length_)	 bitint (Length_)
#define ___ARK_UINT_T__(Length_) unsigned bitint (Length_)

typedef ___ARK_UINT_T__ (1) bit_t;

#define ___ARK__BITINT_TYPE_DECLS__                                                                                    \
	___ARK__DECL_BITINT_TYPE__ (2)                                                                                     \
	___ARK__DECL_BITINT_TYPE__ (4)                                                                                     \
	___ARK__DECL_BITINT_TYPE__ (128)

#define ___ARK__DECL_BITINT_TYPE__(Length_)                                                                            \
	typedef ___ARK_INT_T__ (Length_) i##Length_;                                                                       \
	typedef ___ARK_INT_T__ (Length_) * i##Length_##_p;                                                                 \
	typedef ___ARK_INT_T__ (Length_)* const i##Length_##_P;                                                            \
	typedef const ___ARK_INT_T__ (Length_) I##Length_;                                                                 \
	typedef const ___ARK_INT_T__ (Length_) * I##Length_##_p;                                                           \
	typedef const ___ARK_INT_T__ (Length_)* const I##Length_##_P;

___ARK__BITINT_TYPE_DECLS__

#undef ___ARK__DECL_BITINT_TYPE__

#define ___ARK__DECL_BITINT_TYPE__(Length_)                                                                            \
	typedef ___ARK_UINT_T__ (Length_) u##Length_;                                                                      \
	typedef ___ARK_UINT_T__ (Length_) * u##Length_##_p;                                                                \
	typedef ___ARK_UINT_T__ (Length_)* const u##Length_##_P;                                                           \
	typedef const ___ARK_UINT_T__ (Length_) U##Length_;                                                                \
	typedef const ___ARK_UINT_T__ (Length_) * U##Length_##_p;                                                          \
	typedef const ___ARK_UINT_T__ (Length_)* const U##Length_##_P;

___ARK__BITINT_TYPE_DECLS__

#undef ___ARK__DECL_BITINT_TYPE__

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

typedef size_t		  sz;
typedef const size_t  SZ;
typedef ssize_t		  ssz;
typedef const ssize_t SSZ;
typedef u64			  fault;

typedef u32 flag_t;

#endif /* ARK_INTERNALS_TYPES_H_ */
