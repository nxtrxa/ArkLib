#import "allocators/arklibc_allocator.h"
#import "std/arkstd_bstring.h"
#import "std/arkstd_darray.h"
#import "std/arkstd_osstring.h"
#import "std/arkstd_string.h"
#import "std/arkstd_string_view.h"
#import "std/arkstd_wbstring.h"
#import "std/arkstd_wstring.h"
#import "std/arkstd_wstring_view.h"
#import "std/arkstd_wzstring.h"
#import "std/arkstd_zstring.h"

#define BEGIN_DECLS(Type)
#define END_DECLS(Type)

#undef decl_overridable_symbol
#define decl_overridable_symbol(Type, Name, ...)                                                                       \
	__decl_weak__ Type Name {                                                                                          \
		return (__VA_ARGS__);                                                                                          \
	}

// clang-format off

decl_overridable_symbol (ark_allocator, arkstd_allocator (u0), ark_libc_allocator ())

BEGIN_DECLS (ark_darray)

decl_overridable_symbol (ark_allocator, arkstd_darray_allocator (u0), arkstd_allocator ())

decl_overridable_symbol (sz, arkstd_darray_init_capacity (u0), 8)

decl_overridable_symbol (sz, arkstd_darray_growth_factor (u0), 4.0)

END_DECLS (ark_darray)


BEGIN_DECLS (ark_string)

decl_overridable_symbol (ark_allocator, arkstd_string_allocator(u0), arkstd_allocator())

decl_overridable_symbol (sz, arkstd_string_init_capacity(u0), 16)

END_DECLS (ark_string)
