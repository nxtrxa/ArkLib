#ifndef ARKLIB_INTERNALS_BUILTINS_H_
#define ARKLIB_INTERNALS_BUILTINS_H_

#import "__arklib_features_.h"

ARK_BEGIN

#ifdef ARKLIB_NAMESPACE
	#define LIKELY				ARK_EXPECT
	#define UNLIKELY			ARK_UNLIKELY
	#define PREFETCH			ARK_PREFETCH
	#define UNREACHABLE			ARK_UNREACHABLE
	#define ASSUME_ALIGNED		ARK_ASSUME_ALIGNED
	#define ASSUME				ARK_ASSUME
	#define CHOOSE_EXPR			ARK_CHOOSE_EXPR
	#define TYPES_COMPATIBLE_P	ARK_TYPES_COMPATIBLE_P
	#define CLASSIFY_TYPE		ARK_CLASSIFY_TYPE
	#define IS_CONSTEXPR		ARK_CONSTANT_P
	#define OBJECT_SIZE			ARK_OBJECT_SIZE
	#define DYNAMIC_OBJECT_SIZE ARK_DYNAMIC_OBJECT_SIZE
#endif

/* Branch Hints & Optimization Intrinsics */
#if ARKLIB_HAS_BUILTIN(__builtin_expect)
	#define ARK_EXPECT __builtin_expect
#else
	#define ARK_EXPECT(Cond_) (Cond_)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_prefetch)
	#define ARK_PREFETCH __builtin_prefetch
#else
	#error "__builtin_prefetch not available."
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_unreachable)
	#define ARK_UNREACHABLE() __builtin_unreachable ()
#else
	#define ARK_UNREACHABLE() ARK_PANIC ("Unreachable statement reached")
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_trap)
	#define ARK_TRAP() __builtin_trap ()
#else
	#define ARK_TRAP() ARK_PANIC ("trap triggered")
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_verbose_trap)
	#define ARK_VERBOSE_TRAP __builtin_verbose_trap
#else
	#define ARK_VERBOSE_TRAP(...) ARK_PANIC (__VA_ARGS__)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_assume_aligned)
	#define ARK_ASSUME_ALIGNED __builtin_assume_aligned
#else
	#define ARK_ASSUME_ALIGNED(...) __VA_ARGS__
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_assume)
	#define ARK_ASSUME __builtin_assume
#else
	#define ARK_ASSUME(Cond_)
#endif

/* Expressions & Builtin Trait Abstractions */
#if ARKLIB_HAS_BUILTIN(__builtin_choose_expr)
	#define ARK_CHOOSE_EXPR(Cond_, Then_, Else_) (__builtin_choose_expr (Cond_, Then_, Else_))
#else
	#define ARK_CHOOSE_EXPR(Cond_, Then_, Else_) ((Cond_) ? (Then_) : (Else_))
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_types_compatible_p)
	#define ARK_TYPES_COMPATIBLE_P(T_, U_) __builtin_types_compatible_p (T_, U_)
#else
	#define ARK_TYPES_COMPATIBLE_P(T_, U_) _Generic ((typeof_unqual (U_) {}), T_: 1, default: 0)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_classify_type)
	#define ARK_CLASSIFY_TYPE(Type_) __builtin_classify_type (Type_)
#else
	#error "`__builtin_classify_type` not available."
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_bit_cast)
	#define ARK_BIT_CAST __builtin_bit_cast
#else
	#define ARK_BIT_CAST(Type_, Expr_) *(Type_*)(&(Expr_)) // And hope for the best :)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_constant_p)
	#define ARK_CONSTANT_P(X_) __builtin_constant_p (X_)
#else
	#define ARK_CONSTANT_P(X_) 0
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_object_size)
	#define ARK_OBJECT_SIZE(Ptr_, T_) __builtin_object_size (Ptr_, T_)
#else
	#define ARK_OBJECT_SIZE(Ptr_, T_)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_dynamic_object_size)
	#define ARK_DYNAMIC_OBJECT_SIZE(Ptr_, T_) __builtin_dynamic_object_size (Ptr_, T_)
#else
	#error "`__builtin_dynamic_object_size` not available "
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_clzll)
	#define ARK_CLZLL(X_) __builtin_clzll (X_)
#else
	#define ARK_CLZLL(X_)
#endif


/* Source Location Intrinsics */
#if ARKLIB_HAS_BUILTIN(__builtin_FILE)
	#define ARK_FILE __builtin_FILE ()
#else
	#define ARK_FILE __FILE__
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_FUNCTION)
	#define ARK_FUNCTION __builtin_FUNCTION ()
#else
	#define ARK_FUNCTION __func__
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_index)
	#define ARK_INDEX __builtin_index
#else
	#define ARK_INDEX index
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_rindex)
	#define ARK_RINDEX __builtin_rindex
#else
	#define ARK_RINDEX rindex
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_trivially_relocate)
	#define ARK_TRIVIALLY_RELOCATE __builtin_trivially_relocate
#else
	#define ARK_TRIVIALLY_RELOCATE(DEST, SRC, C) ARK_MEMCPY (DEST, SRC, sizeof (*(DEST)) * C)
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_call_with_static_chain)
	#define ARK_CALL_WITH_STATIC_CHAIN __builtin_call_with_static_chain
#else
	#error "`__builtin_call_with_static_chain` not available"
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_nondeterministic_value)
	#define ARK_NONDETERMINISTIC_VALUE __builtin_nondeterministic_value
#else
	/* Zero initialization as fallback */
	#define ARK_NONDETERMINISTIC_VALUE(X) (typeof (X)) {0}
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_counted_by_ref)
	#define ARK_COUNTED_BY_REF __builtin_counted_by_ref
#else
	#error "`__builtin_counted_by_ref` not available"
#endif

#if ARKLIB_HAS_BUILTIN(__builtin_dump_struct)
	#define ARK_DUMP_STRUCT __builtin_dump_struct
#else
	#error "`__builtin_dump_struct` not available"
#endif


ARK_END

#endif /* ARKLIB_INTERNALS_BUILTINS_H_ */
