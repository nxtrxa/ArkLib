#ifndef ARKDEFS_H_
#define ARKDEFS_H_

/* Standard Library Prerequisites */
#import <alloca.h>
#import <assert.h>
#import <stdalign.h>
#import <stdarg.h>
#import <stdcountof.h>
#import <stddefer.h>
#import <stdlib.h>

#import "__arklib_attributes_.h"
#import "__arklib_bits_.h"
#import "__arklib_builtins_.h"
#import "__arklib_crt_.h"
#import "__arklib_ctl_flow_.h"
#import "__arklib_diag_report_.h"
#import "__arklib_expect_.h"
#import "__arklib_features_.h"
#import "__arklib_ppmanip_.h"
#import "__arklib_sanitizer_.h"
#import "__arklib_type_reflection_.h"
#import "__arklib_type_traits_.h"
#import "__arklib_types_.h"
#import "__arklib_variadic_.h"

// #import "llvm/ptrcheck.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	/**
	 *  @name  ARK_BEGIN
	 *  @kind  macro
	 *  @brief opens the library scope: pushes the diagnostic state, silences the GNU/CLANG
	 *         extension warnings used by arklib and opens the extern "C" block (C++ only).
	 *         Must be paired with ARK_END.
	 **/
	#define BEGIN ARK_BEGIN

	/**
	 *  @name  ARK_END
	 *  @kind  macro
	 *  @brief closes the library scope opened by ARK_BEGIN: closes the extern "C" block
	 *         (C++ only) and restores the diagnostic state.
	 **/
	#define END ARK_END

	/**
	 *  @name  ark_atomic (TYPE)
	 *  @kind  macro (C), function-macro (C++)
	 *  @brief declares an atomic variable.
	 *
	 *  @param TYPE : type to be declared as atomic
	 *
	 *  @notes: If C expands to _Atomic.
	 *          If C++ to std::atomic<TYPE>
	 *
	 **/
	#define atomic ark_atomic

	/**
	 *  @name  ark_raii
	 *  @kind  function-macro
	 *  @brief call, at scope end, a cleanup function. Using __attribute__((__cleanup__(cleanup_func))).

	 *  @param TYPE : typedef(ed) struct type
	 *
	 *  @notes: `cleanup_func` is the result
	 *          of the concatenation of TYPE + _cleanup. Therefore to use this macro TYPE must
	 *          have a TYPE_cleanup function implementation.
	 *
	 **/
	#define raii ark_raii

	/**
	 *  @name  ark_bit_cast
	 *  @kind  function-macro
	 *  @brief wrapper for __builtin_bit_cast, a safe alternative to *(TYPE*)&(EXPR)
	 *
	 *  @param TYPE : type to cast to
	 *  @param EXPR : cast expression
	 *
	 *  @return expression of type TYPE
	 **/
	#define bit_cast ark_bit_cast

	/**
	 *  @name  ark_get_member
	 *  @kind  function-macro
	 *  @brief return a pointer to MEMBER. Useful when dealing with opaque pointers.
	 *
	 *  @param STRUCT      : struct type which has member MEMBER
	 *  @param OBJ_PTR     : opaque poiter of object of type STRUCT
	 *  @param MEMBER_TYPE : type of MEMBER
	 *  @param MEMBER      : target struct member name
	 **/
	#define get_member ark_get_member

	/**
	 *  @name  ark_exchange
	 *  @kind  function-macro
	 *  @brief return old value of PTR and set it to NEW_VALUE.
	 *
	 *  @param PTR       : lvalue
	 *  @param NEW_VALUE : new value of PTR
	 *
	 *  @return old value of PTR
	 **/
	#define exchange ark_exchange

	/**
	 *  @name ark_move
	 *  @kind function-macro
	 *  @brief take the value of PTR and leave it zerod.
	 *
	 *  @param PTR : pointer to be moved
	 *
	 *  @return previous value of PTR
	 */
	#define move ark_move

	/**
	 *  @name  ark_unused
	 *  @kind  function
	 *  @brief suppress no used variable warnings
	 *
	 *  @variadic : unused variables of any type
	 **/
	#define unused ark_unused

	/* ---- aliases: __arklib_crt_.h ---- */

	/**
	 *  @name  ARK_MALLOC
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_malloc if avaible, otherwise to libc `malloc`.
	 **/
	#define MALLOC ARK_MALLOC

	/**
	 *  @name  ARK_ALIGNED_ALLOC
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for libc `aligned_alloc`.
	 **/
	#define ALIGNED_ALLOC ARK_ALIGNED_ALLOC

	/**
	 *  @name  ARK_CALLOC
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_calloc if avaible, otherwise to libc `calloc`.
	 **/
	#define CALLOC ARK_CALLOC

	/**
	 *  @name  ARK_FREE
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_free if avaible, otherwise to libc `free`
	 **/
	#define FREE ARK_FREE

	/**
	 *  @name  ARK_REALLOC
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_realloc if avaible, otherwise to libc `realloc`
	 **/
	#define REALLOC ARK_REALLOC

	/**
	 *  @name  ARK_MEMSET
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_memset if avaible, otherwise to libc `memset`
	 **/
	#define MEMSET ARK_MEMSET

	/**
	 *  @name  ARK_MEMCPY
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_memcpy if avaible, otherwise to libc `memcpy`
	 **/
	#define MEMCPY ARK_MEMCPY

	/**
	 *  @name  ARK_MEMMOVE
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_memmove if avaible, otherwise to libc `memmove`         Expands to the builtin when
	 **/
	#define MEMMOVE ARK_MEMMOVE

	/**
	 *  @name  ARK_MEMCMP
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_memcmp if avaible, otherwise to libc `memcmp`
	 **/
	#define MEMCMP ARK_MEMCMP

	/**
	 *  @name  ARK_MEMCHR
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_memchr if avaible, otherwise to libc `memchr`
	 **/
	#define MEMCHR ARK_MEMCHR

	/**
	 *  @name  ARK_STRLEN
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_strlen if avaible, otherwise to libc `strlen`
	 **/
	#define STRLEN ARK_STRLEN

	/**
	 *  @name  ARK_STRCMP
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_strcmp if avaible, otherwise to libc `strcmp`
	 **/
	#define STRCMP ARK_STRCMP

	/**
	 *  @name  ARK_STRNCMP
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_strncmp if avaible, otherwise to libc `strncmp`
	 **/
	#define STRNCMP ARK_STRNCMP

	/**
	 *  @name  ARK_STRCHR
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_strchr if avaible, otherwise to libc `strchr`
	 **/
	#define STRRCHR ARK_STRRCHR

	/**
	 *  @name  ARK_STRRCHR
	 *  @kind  macro
	 *  @overridable
	 *  @brief wrapper for __builtin_strrchr if avaible, otherwise to libc `strrchr`
	 **/
	#define STRRCHR ARK_STRRCHR


	/* ---- aliases: __arklib_type_traits_.h ---- */

	/**
	 *  @name  ARK_CLASS
	 *  @kind  function-macro
	 *  @brief declares a nominal struct type. Creates the typedefs `NAME` (struct class_NAME)
	 *         and `NAME_p` (pointer to it), then opens the struct definition, so the body
	 *         follows the macro invocation.
	 *
	 *  e.g.  CLASS (Foo,) { i32 x; };
	 *
	 *  @param Name_ : type name
	 *  @param ... : optional attributes, placed before the struct tag
	 **/
	#define CLASS ARK_CLASS

	/**
	 *  @name  ARK_INTERNAL_CLASS
	 *  @kind  function-macro
	 *  @brief same as ARK_CLASS, but the type and pointer typedefs are named with
	 *         ark_internal_symbol (Name_) so they stay out of the public namespace.
	 *
	 *  @param Name_ : type name
	 *  @param ... : optional attributes, placed before the struct tag
	 **/
	#define INTERNAL_CLASS ARK_INTERNAL_CLASS

	/**
	 *  @name  ARK_INTERFACE
	 *  @kind  function-macro
	 *  @brief declares a nominal struct type used as an interface. Creates the typedef `NAME`
	 *         (struct interface_NAME) and opens the struct definition (no pointer typedef).
	 *
	 *  @param Name_ : interface name
	 *  @param ... : optional attributes, placed before the struct tag
	 **/
	#define INTERFACE ARK_INTERFACE

	/**
	 *  @name  ARK_ENUM
	 *  @kind  function-macro
	 *  @brief declares a nominal enum type. Creates the typedef `NAME` (enum enum_NAME) with
	 *         -Wpedantic suppressed (forward typedef of an enum), then opens the enum definition.
	 *
	 *  @param Name_ : enum name
	 *  @param ... : optional attributes or fixed underlying type, placed before the enum tag
	 **/
	#define ENUM ARK_ENUM

	/**
	 *  @name  ARK_UNION
	 *  @kind  function-macro
	 *  @brief declares a nominal union type. Creates the typedef `NAME` (union union_NAME).
	 *
	 *  @param Name_ : union name
	 *  @param ... : union body, e.g. { i32 i; f32 f; }
	 **/
	#define UNION ARK_UNION

	/* ---- aliases: __arklib_diag_report_.h ---- */

	/**
	 *  @name  ARK_INFO
	 *  @kind  function-macro
	 *  @brief prints an informational message with file, function and line.
	 *         Expands to nothing when ARKLIB_ENABLED_INFO is 0.
	 *
	 *  @param fmt : printf-style format string
	 *  @param ... : format arguments
	 *
	 *  @return nullptr (u0*)
	 **/
	#define INFO ARK_INFO

	/**
	 *  @name  ARK_WARN
	 *  @kind  function-macro
	 *  @brief prints a warning with file, function, line and the current errno state.
	 *         Expands to nothing when ARKLIB_ENABLED_WARNINGS is 0.
	 *
	 *  @param fmt : printf-style format string
	 *  @param ... : format arguments
	 *
	 *  @return nullptr (u0*)
	 **/
	#define WARN ARK_WARN

	/**
	 *  @name  ARK_PANIC
	 *  @kind  function-macro
	 *  @brief prints a fatal error with file, function, line and the current errno state, then aborts.
	 *         Always enabled.
	 *
	 *  @param fmt : printf-style format string
	 *  @param ... : format arguments
	 *
	 *  @return never returns
	 **/
	#define PANIC ARK_PANIC

	/**
	 *  @name  ark_report_allocation
	 *  @kind  function-macro
	 *  @brief reports an allocation (type, pointer, size, alignment, location).
	 *         Expands to nothing when ARKLIB_REPORT_ALLOCATIONS is 0.
	 *
	 *  @param AllocType_ : ARK_HEAP_ALLOCATION or ARK_STACK_ALLOCATION
	 *  @param Ptr_ : allocated pointer
	 *  @param Alloc_Sz : allocation size in bytes
	 *  @param Align_ : alignment in bytes
	 *  @param ... : optional printf-style format string and arguments
	 **/
	#define report_allocation ark_report_allocation

	/**
	 *  @name  ark_report_reallocation
	 *  @kind  function-macro
	 *  @brief reports a reallocation (type, old/new pointer, old/new size, alignment, location).
	 *         Expands to nothing when ARKLIB_REPORT_ALLOCATIONS is 0.
	 *
	 *  @param AllocType_ : ARK_HEAP_ALLOCATION or ARK_STACK_ALLOCATION
	 *  @param Old_Ptr_ : pointer before reallocation
	 *  @param New_Ptr_ : pointer after reallocation
	 *  @param Old_Sz_ : size before reallocation in bytes
	 *  @param New_Sz_ : size after reallocation in bytes
	 *  @param Align_ : alignment in bytes
	 *  @param ... : optional printf-style format string and arguments
	 **/
	#define report_reallocation ark_report_reallocation

	/**
	 *  @name  ark_report_deallocation
	 *  @kind  function-macro
	 *  @brief reports a deallocation (pointer, location).
	 *         Expands to nothing when ARKLIB_REPORT_ALLOCATIONS is 0.
	 *
	 *  @param Ptr_ : pointer being freed
	 *  @param ... : optional printf-style format string and arguments
	 **/
	#define report_deallocation ark_report_deallocation

	/* ---- aliases: __arklib_sanitizer_.h ---- */

	/**
	 *  @name  ark_asan_poison_mem
	 *  @kind  function
	 *  @brief marks a memory region as inaccessible for AddressSanitizer / MemorySanitizer.
	 *         No-op when neither sanitizer is enabled.
	 *
	 *  @param mem_ : start of the region
	 *  @param sz_ : size of the region in bytes
	 **/
	#define asan_poison_mem ark_asan_poison_mem

	/**
	 *  @name  ark_asan_unpoison_mem
	 *  @kind  function
	 *  @brief marks a memory region as accessible again for AddressSanitizer / MemorySanitizer.
	 *         No-op when neither sanitizer is enabled.
	 *
	 *  @param mem_ : start of the region
	 *  @param sz_ : size of the region in bytes
	 **/
	#define asan_unpoison_mem ark_asan_unpoison_mem

	/**
	 *  @name  ark_get_objsz
	 *  @kind  function-macro
	 *  @brief returns the size of the object pointed by OBJ (via ARK_OBJECT_SIZE).
	 *         Panics if the size cannot be determined.
	 *
	 *  @param OBJ : pointer to the object
	 *  @param TYPE : type passed to ARK_OBJECT_SIZE
	 *
	 *  @return object size in bytes
	 **/
	#define get_objsz ark_get_objsz

	/**
	 *  @name  ark_get_dynamic_objsz
	 *  @kind  function-macro
	 *  @brief returns the dynamic size of the object pointed by OBJ (via ARK_DYNAMIC_OBJECT_SIZE).
	 *         Warns if the size cannot be determined.
	 *
	 *  @param OBJ  : pointer to the object
	 *  @param TYPE : type passed to ARK_DYNAMIC_OBJECT_SIZE
	 *
	 *  @return object size in bytes, or 0 if unknown
	 **/
	#define get_dynamic_objsz ark_get_dynamic_objsz
#endif

#if ARKLIB_IS_CXX
	#define ark_struct_interface_tag(Tag) Tag
#else
	#define ark_struct_interface_tag(Tag)
#endif

#define ark_struct_interface(Tag, Name, Attrs, Members...)                                                             \
	union {                                                                                                            \
		struct Attrs {                                                                                                 \
			Members                                                                                                    \
		};                                                                                                             \
		struct Attrs ark_struct_interface_tag (Tag) {Members} Name;                                                    \
	} Attrs


typedef $fn (int, ark_compar_fn_t) (U0*, U0*);

#define ark_todo()                                                                                                     \
	do {                                                                                                               \
		(u0) ark_eprintfn ("TODO: {}:{} {} implementation", $file, $line, $fnsig);                                     \
		exit (EXIT_SUCCESS);                                                                                           \
	} while (0)

__decl_cold__ __decl_static_inline__ u0 ark_unused (...) { }


ARK_END

#endif /* ARKDEFS_H_ */
