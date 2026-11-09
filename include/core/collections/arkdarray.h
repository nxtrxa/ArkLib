#ifndef ARKLIB_COLLECTIONS_DARRAY_H_
#define ARKLIB_COLLECTIONS_DARRAY_H_

#import "std/arkstd_darray.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	#define darray					ark_darray
	#define darray_t				ark_darray_t
	#define class_darray			ark_class_darray
	#define class_darray_unwrap		ark_class_darray_unwrap
	#define make_darray				ark_make_darray
	#define destroy_darray			ark_destroy_darray
	#define darray_elemtypeof		ark_darray_typeof
	#define darray_elemszof			ark_darray_elem_szof
	#define darray_alignof			ark_darray_alignof
	#define is_darray_null			ark_is_darray_null
	#define is_darray_empty			ark_is_darray_empty
	#define is_darray_initialized	ark_is_darray_initialized
	#define darray_data				ark_darray_data
	#define darray_size				ark_darray_size
	#define darray_capacity			ark_darray_capacity
	#define darray_resize			ark_darray_resize
	#define darray_allocator		ark_darray_allocator
	#define darray_begin			ark_darray_begin
	#define darray_end				ark_darray_end
	#define darray_reserve			ark_darray_reserve
	#define darray_shrink_to_fit	ark_darray_shrink_to_fit
	#define darray_push_back		ark_darray_push_back
	#define darray_vpush_back		ark_darray_vpush_back
	#define darray_push_front		ark_darray_push_front
	#define darray_vpush_front		ark_darray_vpush_front
	#define darray_emplace_back		ark_darray_emplace_back
	#define darray_emplace_front	ark_darray_emplace_front
	#define darray_insert			ark_darray_insert
	#define darray_static_push_back ark_darray_static_push_back
	#define darray_pop_back			ark_darray_pop_back
	#define darray_pop_back_or		ark_darray_pop_back_or
	#define darray_pop_front		ark_darray_pop_front
	#define darray_erase			ark_darray_erase
	#define darray_swap_remove		ark_darray_swap_remove
	#define darray_ptr				ark_darray_ptr
	#define darray_get				ark_darray_get
	#define darray_at				ark_darray_at
	#define darray_set				ark_darray_set
	#define darray_sort				ark_darray_sort
	#define darray_contains			ark_darray_contains
	#define darray_front			ark_darray_front
	#define darray_back				ark_darray_back
#endif

static constexpr sz ARK_LC_DARRAY_MIN_ALIGNMENT = alignof (u0*) > alignof (sz) ? alignof (u0*) : alignof (sz);

typedef ark_expect (ark_darray, u0*) ark_darray_expect;

#define ark_darray_alignment(Typename)                                                                                 \
	(alignof (Typename) > ARK_LC_DARRAY_MIN_ALIGNMENT) ? alignof (Typename) : ARK_LC_DARRAY_MIN_ALIGNMENT

#define ark_darray_t(Typename) struct ark_pp_concat (ark_darray_, Typename)

#define ark_darray_def(Typename)                                                                                       \
	__decl_aligned__ (ark_darray_alignment (Typename)) struct ark_pp_concat (ark_darray_, Typename) {                  \
		ark_class_lenght_member (sz, _size);                                                                           \
		ark_class_capacity_member (sz, _capacity);                                                                     \
		ark_allocator _allocator;                                                                                      \
		ark_class_iterable_member (Typename, _data, []);                                                               \
	}

#define ark_darray(Typename) ark_darray_def (Typename)*

typedef ark_darray_def (u0_p) ark_darray_t;

typedef ark_darray (u0_p) ark_darray;

#define ark_class_darray(Typename, Da, FaultHandler, ...)                                                              \
	__attr_cleanup__ (ark_darray_cleanup) ark_darray (Typename)                                                        \
		Da = ark_catch (ark_make_darray (Typename __VA_OPT__ (, ) __VA_ARGS__), __except_, FaultHandler (__except_))

#define ark_class_darray_unwrap(Typename, Da, ...)                                                                     \
	__attr_cleanup__ (ark_darray_cleanup) ark_darray (Typename)                                                        \
		Da = ark_make_darray (Typename __VA_OPT__ (, ) __VA_ARGS__).unwrap

/*
 * Introspection
 */
#define ark_darray_hdrsz(Da)	 sizeof (*(Da))
#define ark_darray_typeof(Da)	 typeof ((Da)->_data[0])
#define ark_darray_elem_szof(Da) sizeof ((Da)->_data[0])
#define ark_darray_alignof(Da)	 alignof (*(Da))
#define ark_darray_meta(Da)		 ark_darray_hdrsz (Da), ark_darray_elem_szof (Da), ark_darray_alignof (Da)

#define ark_is_darray_null(Da)		  (!(Da))
#define ark_is_darray_empty(Da)		  (!(Da) || (Da)->_size == 0)
#define ark_is_darray_initialized(Da) (!ark_is_darray_empty (Da))

#define ark_darray_data(Da)		 ((Da) ? (Da)->_data : nullptr)
#define ark_darray_size(Da)		 ((Da) ? (Da)->_size : 0)
#define ark_darray_capacity(Da)	 ((Da) ? (Da)->_capacity : 0)
#define ark_darray_allocator(Da) ((Da) ? (Da)->_allocator : (ark_allocator) {})

/*
 * Iteratarion
 */
#define ark_darray_begin(Da) ((Da) ? (Da)->_data : nullptr)
#define ark_darray_end(Da)	 ((Da) ? (Da)->_data + (Da)->_size : nullptr)

#define $in_darray(Da)	 ARK_DEF_IN_MACRO ((Da), ark_darray)
#define $from_darray(Da) ARK_DEF_FROM_MACRO ((Da), ark_darray)

/*
 * Constructors / Destructors
 */

/**
 * @name `ark_make_darray`
 * @kind  macro
 * @brief constructor.
 *
 * @overload ark_make_darray(Typename)
 * @overload ark_make_darray(Typename, ALLOC_OR_CAP)
 * @overload ark_make_darray(Typename, Allocator, Cap)
 *
 * @param Typename <required> : type of `ark_darray` DATA member
 * @param Allocator <optional> [default : `arkstd_darray_allocator`] : specialized allocator. copied by value.
 * @param Cap <optional> [default : `arkstd_darray_init_capacity`] : `ark_darray` initial capacity.
 * @param ALLOC_OR_CAP <optional> : dispatches on type to `Allocator` or `Cap`
 *
 * @return ark_expect (u0_p) : a pointer to the new allocated `ark_darray` or an `ark_darray_fault` on error
 *
 * `arkstd_darray_init_capacity` inherits its value by the global macro `ARK_G_DARRAY_INIT_CAPACITY`.
 * Therefore it can be redefined to the user desired value. Default is 16.
 **/
#define ark_make_darray(...) ark_pp_concat (ark_make_darray_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

/*
 * @name ark_destroy_darray
 * @kind function-macro
 *
 * @overload ark_destroy_darray(Da)
 * @overload ark_destroy_darray(Da, InnerTypeDestructor)
 * @overload ark_destroy_darray(Da, InnerTypeDestructor, ITDArgs)
 *
 * @param Da <required> : `ark_darray` object. `ark_darray` is already declared as a pointer so dont pass it by
 * reference.
 * @param InnerTypeDestructor <on demand> : free-like function/macro that frees inner type allocations
 * @param ITDArgs <on demand> : additional arguments passed to InnerTypeDestructor
 */
#define ark_destroy_darray(...) ark_pp_concat (ark_destroy_darray_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_destroy_darray_1(Da) ark_allocator_dealloc (Da)

#define ark_destroy_darray_2(Da, InnerTypeDestructor)                                                                  \
	do {                                                                                                               \
		$foreach (e $in_darray (Da)) {                                                                                 \
			InnerTypeDestructor (e);                                                                                   \
		}                                                                                                              \
		ark_allocator_dealloc (Da);                                                                                    \
	} while (0)

#define ark_destroy_darray_3(Da, InnerTypeDestructor, ITDArgs)                                                         \
	do {                                                                                                               \
		$foreach (e $in_darray (Da)) {                                                                                 \
			InnerTypeDestructor (e, ark_pp_unwrap ITDArgs);                                                            \
		}                                                                                                              \
		ark_allocator_dealloc (Da);                                                                                    \
	} while (0)

#define ark_darray_reserve(Da, Cap)                                                                                    \
	__ark_darray_reserve_ (ark_pp_unique_id (__fault_), ark_pp_unique_id (__cap_), (Da), (Cap))

#define ark_darray_push_back(Da, ...)                                                                                  \
	__ark_darray_push_back_ (ark_pp_unique_id (__result_), ark_pp_unique_id (__fault_), (Da), __VA_ARGS__)

/**
 * @name `ark_darray_static_push_back`
 * @kind  macro
 * @brief push a single element. NOP if max capacity is reached.
 *
 * @param Da <required> : `ark_darray` object to push into.
 * @param ... <required(1)> : single element to push
 *
 * @return fault result. ARK_SUCCESS if operation succesed, otherwise the
 **/
#define ark_darray_static_push_back(Da, ...)                                                                           \
	__ark_darray_static_push_back_ (ark_pp_unique_id (__slot_), (Da), __VA_ARGS__)

#define ark_darray_vpush_back(Da, ...)                                                                                 \
	__ark_darray_vpush_back_ (                                                                                         \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__source_), ark_pp_unique_id (__count_), (Da), __VA_ARGS__      \
	)

#define ark_darray_push_front(Da, ...)                                                                                 \
	__ark_darray_push_front_ (ark_pp_unique_id (__result_), ark_pp_unique_id (__elem_), (Da), __VA_ARGS__)

#define ark_darray_append(Da, Src, Count)                                                                              \
	__ark_darray_append_ (                                                                                             \
		ark_pp_unique_id (__result_), ark_pp_unique_id (__count_), (Da), (Src), (Count), ark_darray_elem_szof (Da)     \
	)

#define ark_darray_insert(Da, AT, ...) __ark_darray_insert_ (ark_pp_unique_id (__at_), (Da), (AT), __VA_ARGS__)

#define ark_darray_pop_back(Da, ...) __ark_darray_pop_back_ (Da, ark_pp_nargs (__VA_ARGS__), __VA_ARGS__)

#define ark_darray_pop_front(Da, ...) __ark_darray_pop_front_ (Da, ark_pp_nargs (__VA_ARGS__), __VA_ARGS__)

#define ark_darray_remove(...) ark_pp_concat (ark_darray_remove_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_make_darray_1(Typename)                                                                                    \
	ark_make_darray_fn (                                                                                               \
		arkstd_darray_allocator (),                                                                                    \
		arkstd_darray_init_capacity (),                                                                                \
		sizeof (ark_darray_t (Typename)),                                                                              \
		sizeof (Typename),                                                                                             \
		ark_darray_alignment (Typename)                                                                                \
	)

#define ark_make_darray_2(Typename, ALLOC_OR_CAP)                                                                      \
	ark_make_darray_fn (                                                                                               \
		(ALLOC_OR_CAP), sizeof (ark_darray_t (Typename)), sizeof (Typename), ark_darray_alignment (Typename)           \
	)

#define ark_make_darray_3(Typename, Allocator, Cap)                                                                    \
	ark_make_darray_fn (                                                                                               \
		(Allocator), (Cap), sizeof (ark_darray_t (Typename)), sizeof (Typename), ark_darray_alignment (Typename)       \
	)

#define __ark_darray_ref_(Da) ark_reinterpret_cast (ark_darray*, &(Da))
#define __ark_darray_end_(Da) ((Da)->_data + ((Da)->_size))

#define __ark_darray_auth_type_(Da, ELEM) $static_assert (ark_darray_elem_szof (Da) == sizeof (ELEM))

#define __ark_darray_reserve_(F, C, Da, Cap)                                                                           \
	({                                                                                                                 \
		ark_darray_fault F = {};                                                                                       \
		sz				 C = Cap;                                                                                      \
		if (C > ark_darray_capacity (Da)) {                                                                            \
			F = ark_darray_reserve_fn (__ark_darray_ref_ (Da), Cap, ark_darray_meta (Da));                             \
		} else if (C < ark_darray_capacity (Da)) {                                                                     \
			F = ark_darray_shrink_to_fit_fn (__ark_darray_ref_ (Da), ark_darray_meta (Da));                            \
		}                                                                                                              \
		F;                                                                                                             \
	})

#define __ark_darray_push_back_(R, F, Da, ...)                                                                         \
	ARKLIB_PRAGMA_PUSH                                                                                                 \
	ARKLIB_PRAGMA_IGNORE ("-Wpedantic")                                                                                \
	({                                                                                                                 \
		ark_darray_expect R = {};                                                                                      \
		fault			  F = ARK_SUCCESS;                                                                             \
		$unlikely (Da->_size > Da->_capacity) {                                                                        \
			F = ark_darray_grow_fn (__ark_darray_ref_ (Da), 1, arkstd_darray_growth_factor (), ark_darray_meta (Da));  \
		}                                                                                                              \
		ark_expect_on_success (F) {                                                                                    \
			Da->_data[Da->_size++] = (ark_darray_typeof (Da))__VA_ARGS__;                                              \
			R					   = (ark_darray_expect) {.unwrap = __ark_darray_end_ (Da)};                           \
		}                                                                                                              \
		(F == ARK_SUCCESS) ? R : (ark_darray_expect) {._fault = F};                                                    \
	}) ARKLIB_PRAGMA_POP

#define __ark_darray_vpush_back_(F, S, C, Da, ...)                                                                     \
	({                                                                                                                 \
		ark_darray_typeof (Da) S[] = {__VA_ARGS__};                                                                    \
		__ark_darray_append_ (F, C, Da, S, countof (S), ark_darray_elem_szof (Da));                                    \
	})

#define __ark_darray_static_push_back_(F, Da, ...)                                                                     \
	({                                                                                                                 \
		fault = ARK_DARRAY_IS_FULL;                                                                                    \
		$likely (Da->_size < Da->_capacity) {                                                                          \
			F					   = ARK_SUCCESS;                                                                      \
			Da->_data[Da->_size++] = (ark_darray_typeof (Da))__VA_ARGS__;                                              \
		}                                                                                                              \
		F;                                                                                                             \
	})

#define __ark_darray_static_vpush_back_(F, C, Da, ...)                                                                 \
	({                                                                                                                 \
		fault = ARK_DARRAY_IS_FULL;                                                                                    \
		$likely (Da->_size < Da->_capacity) {                                                                          \
			F					   = ARK_SUCCESS;                                                                      \
			Da->_data[Da->_size++] = (ark_darray_typeof (Da))__VA_ARGS__;                                              \
		}                                                                                                              \
		F;                                                                                                             \
	})

#define __ark_darray_append_(F, C, Da, Src, Count, ElemSz)                                                             \
	({                                                                                                                 \
		sz	  C = Count;                                                                                               \
		fault F = ARK_SUCCESS;                                                                                         \
		$unlikely (C > Da->_capacity - Da->_size) {                                                                    \
			F = ark_darray_grow_fn (__ark_darray_ref_ (Da), C, arkstd_darray_growth_factor (), ark_darray_meta (Da));  \
		}                                                                                                              \
		ark_expect_on_success (F) {                                                                                    \
			ARK_MEMCPY (Da->_data + Da->_size, Src, C * ElemSz);                                                       \
			Da->_size += C;                                                                                            \
		}                                                                                                              \
		F;                                                                                                             \
	})

#define __ark_darray_static_append_(F, C, Da, Src, Count, ElemSz)                                                      \
	({                                                                                                                 \
		sz	  C = Count;                                                                                               \
		fault F = ARK_DARRAY_IS_FULL;                                                                                  \
		$unlikely (C > Da->_capacity - Da->_size) {                                                                    \
			F = ARK_SUCCESS;                                                                                           \
			ARK_MEMCPY (Da->_data + Da->_size, Src, C * ElemSz);                                                       \
			Da->_size += C;                                                                                            \
		}                                                                                                              \
		F;                                                                                                             \
	})

// static ark_expect(ark_darray, u0*) __ark_darray_append_fn_ (ark_darray* da_, u0* src_, sz count_, sz elem_sz_) {
// 	ARK_MEMCPY ((*da_)->_data + ((*da_)->_size * elem_sz_), src_, count_ * elem_sz_);
// 	(*da_)->_size += count_;
// 	return ark_expected ((*da_)->_data + ((*da_)->_size * elem_sz_));
// }

ark_faultdefs (ARK_DARRAY_OUT_OF_MEMORY, ARK_DARRAY_SIZE_OVERFLOW, ARK_DARRAY_INDEX_OUT_OF_RANGE, ARK_DARRAY_IS_FULL);

ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (ark_allocator allocator_, sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

__decl_static_inline__ __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (ark_allocator allocator_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	return ark_make_darray_fn (allocator_, arkstd_darray_init_capacity (), hdr_sz_, elem_sz_, alignment_);
}

__decl_static_inline__ __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	return ark_make_darray_fn (arkstd_darray_allocator (), capacity_, hdr_sz_, elem_sz_, alignment_);
}


ARKAPI __decl_nodiscard__ fault
ark_darray_reserve_fn (ark_darray* darray_, sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault
ark_darray_shrink_to_fit_fn (ark_darray* darray_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault ark_darray_grow_fn (
	ark_darray* darray_, sz extra_, f64 grow_factor_num_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;

__decl_static_inline__ u0 ark_darray_cleanup (u0* darray_) {
	ark_darray da = *ark_reinterpret_cast (ark_darray*, darray_);
	ark_allocator_dealloc (da);
}

ARK_END

#endif /* ARKLIB_COLLECTIONS_DARRAY_H_ */
