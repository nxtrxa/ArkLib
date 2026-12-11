/*
 * @Copyright (c) 2026 Murilo Gonzalez. All Rights Reserved.
 *
 *              ARKLIB DARRAY (DYNAMIC ARRAY)
 *
 */

#ifndef ARKLIB_COLLECTIONS_DARRAY_H_
#define ARKLIB_COLLECTIONS_DARRAY_H_

#import "allocators/arklibc_allocator.h"
#import "arkslice.h"
#import "arkview.h"
#import "globals/arkdarray.h"
#import "interfaces/arkdynamic_buffer_interface.h"

ARK_BEGIN

static constexpr sz ark_darray_min_align = alignof (u0*) > alignof (sz) ? alignof (u0*) : alignof (sz);

/*
 * i.e. the expected pointer can be a pointer to an dynamic array
 * returned by `ark_make_darray` or a pointer to a darray's element
 */
typedef ark_expect (ARK_POINTER, u0* __nullable__) ark_darray_expect;

ark_faultdef (
	ARK_DARRAY_OUT_OF_BOUNDS_ACCESS,
	ARK_DARRAY_INDEX_OUT_OF_BOUNDS,
	ARK_DARRAY_ARITHMETIC_OVERFLOW,
	ARK_DARRAY_BUFFERS_OVERLAP,
	ARK_DARRAY_INVALID_INDEX,
	ARK_DARRAY_OUT_OF_MEMORY,
	ARK_DARRAY_POP_OVERFLOW,
	ARK_DARRAY_IS_EMPTY,
	ARK_DARRAY_IS_FULL
);

#define ark_darray_alignment(Typename)                                                                                 \
	(alignof (Typename) > ark_darray_min_align) ? alignof (Typename) : ark_darray_min_align

#define ark_darray_t(Typename) struct ark_pp_concat (Typename, _darray)

#define ark_darray_def(Typename)                                                                                       \
	__decl_aligned__ (ark_darray_alignment (Typename)) ark_darray_t (Typename) {                                       \
		ark_impl_allocator ();                                                                                         \
		ark_impl_dynamic_buffer (Typename);                                                                            \
	}

#define ark_darray(Typename) ark_darray_def (Typename)*

typedef ark_darray_def (u0_p) ark_darray_t;

typedef ark_darray (u0_p) ark_darray;

#define ark_class_darray(Typename, Da, FaultHandler, Args...)                                                          \
	__attr_cleanup__ (ark_darray_cleanup) ark_darray (Typename)                                                        \
		Da = $catch (ark_make_darray (Typename __VA_OPT__ (, ) Args), __ark_fault_, FaultHandler (__ark_fault_))

#define ark_class_darray_unwrap(Typename, Da, Args...)                                                                 \
	__attr_cleanup__ (ark_darray_cleanup) ark_darray (Typename)                                                        \
		Da = ark_make_darray (Typename __VA_OPT__ (, ) Args).unwrap

/*
 * Introspection
 */
#define ark_darray_elem_szof(Da) sizeof ((Da)->_data[0])
#define ark_darray_alignof(Da)	 alignof (*(Da))
#define ark_darray_typeof(Da)	 typeof ((Da)->_data[0])
#define ark_darray_hdrsz(Da)	 sizeof (*(Da))
#define ark_darray_meta(Da)		 ark_darray_hdrsz (Da), ark_darray_elem_szof (Da), ark_darray_alignof (Da)
#define ark_darray_ref(Da)		 ark_bit_cast (ark_darray*, &(Da))

#define ark_darray_is_empty(Da) (!(Da) || (Da)->_size == 0)

#define ark_darray_allocator(Da) ((Da)->_allocator)
#define ark_darray_capacity(Da)	 ((Da)->_capacity)
#define ark_darray_data(Da)		 ((Da)->_data)
#define ark_darray_size(Da)		 ((Da)->_size)

/*
 * Iteration
 */
#define ark_darray_begin(Da) ((Da)->_data)
#define ark_darray_end(Da)	 ((Da)->_data + (Da)->_size)

#define ark_darray_cbegin(Da) (const ark_darray_typeof (Da)* const)((Da)->_data)
#define ark_darray_cend(Da)	  (const ark_darray_typeof (Da)* const)((Da)->_data + (Da)->_size)

#define $from_darray(Da) ARK_DEF_FROM_MACRO ((Da), ark_darray)
#define $in_darray(Da)	 ARK_DEF_IN_MACRO ((Da), ark_darray)

/*
 * Constructors / Destructors
 */

/**
 *  @name  ark_make_darray
 *  @kind  function-macro
 *  @brief `ark_darray` constructor.
 *
 *  @overload ark_expect_darray ark_make_darray(Typename)
 *  @overload ark_expect_darray ark_make_darray(Typename, AllocOrCap)
 *  @overload ark_expect_darray ark_make_darray(Typename, Allocator, Cap)
 *
 *  @param Typename <required> :  `ark_darray` inner type.
 *  @param Allocator <optional> [default : `ARK_DARRAY_ALLOCATOR`] : specialized allocator. Copied by value.
 *  @param Cap <optional> [default : `ARK_DARRAY_INIT_CAPACITY`] : `ark_darray` initial capacity.
 *  @param AllocOrCap <optional> : dispatches on type to ALLOCATOR or CAP
 *
 *  @return an ark_expect object, with a pointer to the new allocated `ark_darray`.
 **/
#define ark_make_darray(...) ark_pp_concat (__ark_make_darray_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

/**
 *  @name  ark_destroy_darray
 *  @kind  function-macro
 *  @brief `ark_darray` destructor.
 *
 *  @overload u0 ark_destroy_darray(Da)
 *  @overload u0 ark_destroy_darray(Da, InnerTypeDestructor)
 *  @overload u0 ark_destroy_darray(Da, InnerTypeDestructor, ITDArgs)
 *
 *  @param Da <required>                   : `ark_darray` object. Any `ark_darray` object is automatically declared
 * as a pointer so do not pass it by reference.
 *  @param InnerTypeDestructor <on demand> : free-like function/function-macro that deallocates inner type
 * allocations
 *  @param ITDArgs <on demand>             : additional arguments passed to InnerTypeDestructor
 **/
#define ark_destroy_darray(...) ark_pp_concat (__ark_destroy_darray_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_darray_reserve(Da, Cap) ark_darray_reserve_fn (ark_darray_ref (Da), Cap, ark_darray_meta (Da));

#define ark_darray_resize(Da, Sz)

#define ark_darray_shrink_to_fit(Da) ark_darray_shrink_to_fit_fn (ark_darray_ref (Da), ark_darray_meta (Da))

#define ark_darray_push_back(Da, ...)                                                                                  \
	__ark_darray_push_back_ (ark_pp_unique_id (__fault_), ark_pp_unique_id (__value_), (Da), __VA_ARGS__)

/**
 * @name `ark_darray_static_push_back`
 * @kind  macro
 * @brief push a single element. NOP if max capacity is reached.
 *
 * @param Da <required> : `ark_darray` object to push into.
 * @param ... <required(1)> : single element to push
 *
 * @return fault result. $SUCCESS if operation succesed, otherwise the
 **/
#define ark_darray_static_push_back(Da, ...)                                                                           \
	__ark_darray_static_push_back_ (ark_pp_unique_id (__value_), (Da), __VA_ARGS__)

#define ark_darray_vpush_back(Da, ...)                                                                                 \
	__ark_darray_vpush_back_ (                                                                                         \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__source_), ark_pp_unique_id (__count_), (Da), __VA_ARGS__      \
	)

#define ark_darray_static_vpush_back(Da, ...)                                                                          \
	__ark_darray_static_vpush_back_ (                                                                                  \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__source_), ark_pp_unique_id (__count_), (Da), __VA_ARGS__      \
	)

#define ark_darray_push_front(Da, ...)                                                                                 \
	__ark_darray_push_front_ (ark_pp_unique_id (__fault_), ark_pp_unique_id (__value_), (Da), __VA_ARGS__)

#define ark_darray_static_push_front(Da, ...)                                                                          \
	__ark_darray_static_push_front_ (                                                                                  \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__value_), ark_pp_unique_id (__darray_), (Da), __VA_ARGS__      \
	)

#define ark_darray_vpush_front(Da, ...)                                                                                \
	__ark_darray_vpush_front_ (                                                                                        \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__source_), ark_pp_unique_id (__count_), (Da), __VA_ARGS__      \
	)

#define ark_darray_static_vpush_front(Da, ...)                                                                         \
	__ark_darray_static_vpush_front_ (                                                                                 \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__source_), ark_pp_unique_id (__count_), (Da), __VA_ARGS__      \
	)

#define ark_darray_append(Da, Count, Src)                                                                              \
	__ark_darray_append_ (                                                                                             \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__count_), (Da), (Src), (Count), ark_darray_elem_szof (Da)      \
	)

#define ark_darray_static_append(Da, Src, Count)                                                                       \
	__ark_darray_static_append_ (                                                                                      \
		ark_pp_unique_id (__darray_),                                                                                  \
		ark_pp_unique_id (__fault_),                                                                                   \
		ark_pp_unique_id (__count_),                                                                                   \
		(Da),                                                                                                          \
		(Src),                                                                                                         \
		(Count),                                                                                                       \
		ark_darray_elem_szof (Da)                                                                                      \
	)

#define ark_darray_vappend(Da, ...) __ark_darray_vappend_ (ark_pp_unique_id (__sources_), (Da), __VA_ARGS__)

#define ark_darray_static_vappend(Da, ...)                                                                             \
	__ark_darray_static_vappend_ (ark_pp_unique_id (__sources_), (Da), __VA_ARGS__)

#define ark_darray_prepend(Da, Src, Count)                                                                             \
	__ark_darray_prepend_ (                                                                                            \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__count_), (Da), (Src), (Count), ark_darray_elem_szof (Da)      \
	)

#define ark_darray_static_prepend(Da, Src, Count)                                                                      \
	__ark_darray_static_prepend_ (                                                                                     \
		ark_pp_unique_id (__fault_), ark_pp_unique_id (__count_), (Da), (Src), (Count), ark_darray_elem_szof (Da)      \
	)

#define ark_darray_vprepend(Da, ...) __ark_darray_vprepend_ (ark_pp_unique_id (__sources_), (Da), __VA_ARGS__)

#define ark_darray_static_vprepend(Da, ...)                                                                            \
	__ark_darray_static_vprepend_ (ark_pp_unique_id (__sources_), (Da), __VA_ARGS__)

#define ark_darray_insert(Da, At, ...) __ark_darray_insert_ (ark_pp_unique_id (__value_), (Da), (At), __VA_ARGS__)

#define ark_darray_static_insert(Da, At, ...)                                                                          \
	__ark_darray_static_insert_ (ark_pp_unique_id (__at_), (Da), (At), __VA_ARGS__)

#define ark_darray_pop_back(...)                                                                                       \
	ark_pp_concat (__ark_darray_pop_back_, ark_pp_nargs (__VA_ARGS__)) (                                               \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__fault_), __VA_ARGS__                                         \
	)

#define ark_darray_pop_front(...)                                                                                      \
	ark_pp_concat (__ark_darray_pop_front_, ark_pp_nargs (__VA_ARGS__)) (                                              \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__fault_), __VA_ARGS__                                         \
	)

#define ark_darray_erase(...)                                                                                          \
	ark_pp_concat (__ark_darray_erase_, ark_pp_nargs (__VA_ARGS__)) (                                                  \
		ark_pp_unique_id (__darray_),                                                                                  \
		ark_pp_unique_id (__fault_),                                                                                   \
		ark_pp_unique_id (__begin_),                                                                                   \
		ark_pp_unique_id (__end_),                                                                                     \
		ark_pp_unique_id (__tail_),                                                                                    \
		__VA_ARGS__                                                                                                    \
	)

#define ark_darray_delete_back(...)                                                                                    \
	ark_pp_concat (__ark_darray_delete_back_, ark_pp_nargs (__VA_ARGS__)) (                                            \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__fault_), ark_pp_unique_id (__count_), __VA_ARGS__            \
	)

#define ark_darray_delete_front(...)                                                                                   \
	ark_pp_concat (__ark_darray_delete_front_, ark_pp_nargs (__VA_ARGS__)) (                                           \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__fault_), ark_pp_unique_id (__count_), __VA_ARGS__            \
	)

#define ark_darray_delete(...)                                                                                         \
	ark_pp_concat (__ark_darray_delete_, ark_pp_nargs (__VA_ARGS__)) (                                                 \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__fault_), ark_pp_unique_id (__at_), __VA_ARGS__               \
	)

#define ark_darray_swap(Da1, Da2)

#define ark_darray_get(Da, Idx)                                                                                        \
	__ark_darray_get_ (                                                                                                \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__idx_), ark_pp_unique_id (__fault_), (Da), (Idx)              \
	)

#define ark_darray_getref(Da, Idx)                                                                                     \
	__ark_darray_getref_ (                                                                                             \
		ark_pp_unique_id (__darray_), ark_pp_unique_id (__idx_), ark_pp_unique_id (__fault_), (Da), (Idx)              \
	)

/*
 *  Types interop
 */

#define ark_darray_view(...) ark_pp_concat (__ark_darray_view_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_darray_slice(...)                                                                                          \
	ark_pp_concat (__ark_darray_slice_, ark_pp_nargs (__VA_ARGS__)) (ark_pp_unique_id (__darray_), __VA_ARGS__)

#define ark_darray_iterator(Typename, Da)                                                                              \
	({                                                                                                                 \
		$static_assert ($typematch (ark_darray_typeof (Da), Typename));                                                \
		ark_make_iterator (Typename, ark_darray_begin (Da), ark_darray_end (Da));                                      \
	})

/*
 * Implemetations for overloaded macros and/or macros that require unique identifiers
 */

/*
 * `ark_make_darray`
 */
#define __ark_make_darray_1(Typename, ...)                                                                             \
	ark_make_darray_fn (                                                                                               \
		ARK_DARRAY_ALLOCATOR,                                                                                          \
		ARK_DARRAY_INIT_CAPACITY,                                                                                      \
		sizeof (ark_darray_t (Typename)),                                                                              \
		sizeof (Typename),                                                                                             \
		ark_darray_alignment (Typename)                                                                                \
	)

#define __ark_make_darray_2(Typename, AllocOrCap)                                                                      \
	ark_make_darray_fn (                                                                                               \
		(AllocOrCap), sizeof (ark_darray_t (Typename)), sizeof (Typename), ark_darray_alignment (Typename)             \
	)

#define __ark_make_darray_3(Typename, Allocator, Cap)                                                                  \
	ark_make_darray_fn (                                                                                               \
		(Allocator), (Cap), sizeof (ark_darray_t (Typename)), sizeof (Typename), ark_darray_alignment (Typename)       \
	)

/*
 * `ark_destroy_darray`
 */
#define __ark_destroy_darray_1(Da) ark_allocator_dealloc (Da)

#define __ark_destroy_darray_2(Da, InnerTypeDestructor)                                                                \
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

/*
 * `ark_darray_push_back`
 */
#define __ark_darray_push_back_(f, v, Da, ...)                                                                         \
	({                                                                                                                 \
		fault f = $SUCCESS;                                                                                            \
		$unlikely ((Da)->_size == (Da)->_capacity) {                                                                   \
			f = ark_darray_grow (ark_darray_ref (Da), 1, ARK_DARRAY_GROWTH_FACTOR, ark_darray_meta (Da));              \
		}                                                                                                              \
		ark_expect_on_success (f) {                                                                                    \
			ark_darray_typeof (Da) v   = __VA_ARGS__;                                                                  \
			(Da)->_data[(Da)->_size++] = v;                                                                            \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_static_push_back_(v, Da, ...)                                                                     \
	({                                                                                                                 \
		ark_darray_typeof (Da) v = __VA_ARGS__;                                                                        \
		ark_darray_insert_fn (ark_darray_ref (Da), Da->_size, &v, false, ark_darray_meta (Da));                        \
	})

#define __ark_darray_vpush_back_(f, S, c, Da, ...)                                                                     \
	({                                                                                                                 \
		ark_darray_typeof (Da) S[] = {__VA_ARGS__};                                                                    \
		__ark_darray_append_ (f, c, Da, S, countof (S), ark_darray_elem_szof (Da));                                    \
	})


#define __ark_darray_static_vpush_back_(f, S, c, Da, ...)                                                              \
	({                                                                                                                 \
		ark_darray_typeof (Da) S[] = {__VA_ARGS__};                                                                    \
		__ark_darray_static_append_ (ark_pp_unique_id (__darray_), f, c, Da, S, countof (S));                          \
	})

#define __ark_darray_push_front_(f, v, Da, ...)                                                                        \
	({                                                                                                                 \
		ark_darray_typeof (Da) v = __VA_ARGS__;                                                                        \
		ark_darray_insert_fn (ark_darray_ref (Da), 0, &v, true, ark_darray_meta (Da));                                 \
	})


#define __ark_darray_static_push_front_(f, v, Da, ...)                                                                 \
	({                                                                                                                 \
		ark_darray_typeof (Da) v = __VA_ARGS__;                                                                        \
		ark_darray_insert_fn (ark_darray_ref (Da), 0, &v, false, ark_darray_meta (Da));                                \
	})

#define __ark_darray_vpush_front_(f, S, c, Da, ...)                                                                    \
	({                                                                                                                 \
		ark_darray_typeof (Da) S[] = {__VA_ARGS__};                                                                    \
		__ark_darray_prepend_ (f, c, Da, S, countof (S), ark_darray_elem_szof (Da));                                   \
	})

#define __ark_darray_static_vpush_front_(f, S, c, Da, ...)                                                             \
	({                                                                                                                 \
		ark_darray_typeof (Da) S[] = {__VA_ARGS__};                                                                    \
		__ark_darray_static_prepend_ (f, c, Da, S, countof (S), ark_darray_elem_szof (Da));                            \
	})

#define __ark_darray_append_(f, c, Da, Src, Count, ElemSz)                                                             \
	({                                                                                                                 \
		fault f = $SUCCESS;                                                                                            \
		sz	  c = Count;                                                                                               \
		$unlikely (c > Da->_capacity - Da->_size) {                                                                    \
			f = ark_darray_grow (ark_darray_ref (Da), c, ARK_DARRAY_GROWTH_FACTOR, ark_darray_meta (Da));              \
		}                                                                                                              \
		ark_expect_on_success (f) {                                                                                    \
			ARK_MEMCPY (Da->_data + Da->_size, Src, c * ElemSz);                                                       \
			Da->_size += c;                                                                                            \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_static_append_(da, f, c, Da, Src, Count)                                                          \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (c <= da->_capacity - da->_size) {                                                                     \
			f = $SUCCESS;                                                                                              \
			ARK_MEMCPY (da->_data + da->_size, Src, c * ark_darray_elem_szof (da));                                    \
			da->_size += c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? f : ark_fault (ARK_DARRAY_IS_FULL, "ark_darray_static_append");                              \
	})

#define __ark_darray_vappend_(ss, Da, ...)                                                                             \
	({                                                                                                                 \
		const struct {                                                                                                 \
			sz count;                                                                                                  \
			ark_darray_typeof (Da) * src;                                                                              \
		} ss[] = {__VA_ARGS__};                                                                                        \
		ark_darray_vappend_back_fn (                                                                                   \
			ark_darray_ref (Da), ark_slice_ref (ss), countof (ss), true, ark_darray_meta (Da)                          \
		);                                                                                                             \
	})

#define __ark_darray_static_vappend_(ss, Da, ...)                                                                      \
	({                                                                                                                 \
		const struct {                                                                                                 \
			sz count;                                                                                                  \
			ark_darray_typeof (Da) * src;                                                                              \
		} ss[] = {__VA_ARGS__};                                                                                        \
		ark_darray_vappend_back_fn (                                                                                   \
			ark_darray_ref (Da), ark_slice_ref (ss), countof (ss), false, ark_darray_meta (Da)                         \
		);                                                                                                             \
	})


#define __ark_darray_prepend_(f, c, Da, Src, Count, ElemSz)                                                            \
	({                                                                                                                 \
		$static_assert ($typematch ((*Da->_data), (*Src)));                                                            \
		fault f = $SUCCESS;                                                                                            \
		sz	  c = Count;                                                                                               \
		$unlikely (c > Da->_capacity - Da->_size) {                                                                    \
			f = ark_darray_grow (ark_darray_ref (Da), c, ARK_DARRAY_GROWTH_FACTOR, ark_darray_meta (Da));              \
		}                                                                                                              \
		ark_expect_on_success (f) {                                                                                    \
			ARK_MEMMOVE (Da->_data + c, Da->_data, Da->_size * ark_darray_elem_szof (Da));                             \
			ARK_MEMCPY (Da->_data, Src, c * ark_darray_elem_szof (Da));                                                \
			Da->_size += c;                                                                                            \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_static_prepend_(f, c, Da, Src, Count, ElemSz)                                                     \
	({                                                                                                                 \
		fault f = $NOP;                                                                                                \
		sz	  c = Count;                                                                                               \
		$likely (c <= Da->_capacity - Da->_size) {                                                                     \
			f = $SUCCESS;                                                                                              \
			ARK_MEMMOVE (Da->_data + c, Da->_data, Da->_size * ark_darray_elem_szof (Da));                             \
			ARK_MEMCPY (Da->_data, Src, c * ark_darray_elem_szof (Da));                                                \
			Da->_size += c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? f : ark_fault (ARK_DARRAY_IS_FULL, "ark_darray_static_append");                              \
	})

#define __ark_darray_vprepend_(ss, Da, ...)                                                                            \
	({                                                                                                                 \
		struct {                                                                                                       \
			sz count;                                                                                                  \
			ark_darray_typeof (Da) * src;                                                                              \
		} ss[] = {__VA_ARGS__};                                                                                        \
		ark_darray_vappend_front_fn (                                                                                  \
			ark_darray_ref (Da), ark_slice_ref (ss), countof (ss), true, ark_darray_meta (Da)                          \
		);                                                                                                             \
	})

#define __ark_darray_static_vprepend_(ss, Da, ...)                                                                     \
	({                                                                                                                 \
		struct {                                                                                                       \
			sz count;                                                                                                  \
			ark_darray_typeof (Da) * src;                                                                              \
		} ss[] = {__VA_ARGS__};                                                                                        \
		ark_darray_vappend_front_fn (                                                                                  \
			ark_darray_ref (Da), ark_slice_ref (ss), countof (ss), false, ark_darray_meta (Da)                         \
		);                                                                                                             \
	})

#define __ark_darray_insert_(v, Da, At, ...)                                                                           \
	({                                                                                                                 \
		ark_darray_typeof (Da) v = __VA_ARGS__;                                                                        \
		ark_darray_insert_fn (ark_darray_ref (Da), At, &v, true, ark_darray_meta (Da));                                \
	})

#define __ark_darray_static_insert_(f, at, v, Da, At, ...)                                                             \
	({                                                                                                                 \
		ark_darray_typeof (Da) v = __VA_ARGS__;                                                                        \
		ark_darray_insert_fn (ark_darray_ref (Da), At, &v, false, ark_darray_meta (Da));                               \
	})

/*
 * `ark_darray_pop_back`
 */
#define __ark_darray_pop_back_1(da, f, Da)                                                                             \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		fault f	 = $NOP;                                                                                               \
		$likely (da->_size > 0) {                                                                                      \
			f = $SUCCESS;                                                                                              \
			da->_size--;                                                                                               \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_pop_back_2(da, f, Da, InnerTypeDestructor)                                                        \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		fault f	 = $NOP;                                                                                               \
		$likely (da->_size > 0) {                                                                                      \
			f = $SUCCESS;                                                                                              \
			InnerTypeDestructor (da->_data + --da->_size);                                                             \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

/*
 * `ark_darray_pop_front`
 */
#define __ark_darray_pop_front_1(da, f, Da)                                                                            \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		$likely (da->_size > 0) {                                                                                      \
			f = $SUCCESS;                                                                                              \
			ARK_MEMMOVE (ark_darray_begin (da), ark_darray_begin (da) + 1, --da->_size * ark_darray_elem_szof (da));   \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_pop_front_2(da, f, Da, InnerTypeDestructor)                                                       \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		$likely (da->_size > 0) {                                                                                      \
			f = $SUCCESS;                                                                                              \
			InnerTypeDestructor (ark_darray_begin (da));                                                               \
			ARK_MEMMOVE (ark_darray_begin (da), ark_darray_begin (da) + 1, --da->_size * ark_darray_elem_szof (da));   \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

/*
 * `ark_darray_erase`
 */
#define __ark_darray_erase_3(da, f, b, e, t, Da, Begin, End)                                                           \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		sz	  b = (Begin), e = (End), t;                                                                               \
		fault f = ark_darray_check_bounds (                                                                            \
			ark_darray_ref (da), ark_darray_begin (da) + b, ark_darray_begin (da) + e, &t, ark_darray_meta (da)        \
		);                                                                                                             \
		ark_expect_on_success (f) {                                                                                    \
			ARK_MEMMOVE (ark_darray_begin (da) + b, ark_darray_begin (da) + e + 1, t * ark_darray_elem_szof (da));     \
			da->_size -= e - b + 1;                                                                                    \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_erase_4(da, f, b, e, t, Da, Begin, End, InnerTypeDestructor)                                      \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		sz	  b = (Begin), e = (End), t;                                                                               \
		fault f = ark_darray_check_bounds (                                                                            \
			ark_darray_ref (da), ark_darray_begin (da) + b, ark_darray_begin (da) + e, &t, ark_darray_meta (da)        \
		);                                                                                                             \
		ark_expect_on_success (f) {                                                                                    \
			sz c = e - b + 1;                                                                                          \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (ark_darray_begin (da) + (b + i));                                                 \
			}                                                                                                          \
			ARK_MEMMOVE (ark_darray_begin (da) + b, ark_darray_begin (da) + e + 1, t * ark_darray_elem_szof (da));     \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_erase_5(da, f, b, e, t, Da, Begin, End, InnerTypeDestructor, ITDArgs)                             \
	({                                                                                                                 \
		auto  da = (Da);                                                                                               \
		sz	  b = (Begin), e = (End), t;                                                                               \
		fault f = ark_darray_check_bounds (                                                                            \
			ark_darray_ref (da), ark_darray_begin (da) + b, ark_darray_begin (da) + e, &t, ark_darray_meta (da)        \
		);                                                                                                             \
		ark_expect_on_success (f) {                                                                                    \
			sz c = e - b + 1;                                                                                          \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (ark_darray_begin (da) + (b + i), ark_pp_unwrap ITDArgs);                          \
			}                                                                                                          \
			ARK_MEMMOVE (ark_darray_begin (da) + b, ark_darray_begin (da) + e + 1, t * ark_darray_elem_szof (da));     \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		f;                                                                                                             \
	})

/*
 * `ark_darray_delete_back`
 */
#define __ark_darray_delete_back_2(da, f, c, Da, Count)                                                                \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f		   = $SUCCESS;                                                                                     \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_delete_back_3(da, f, c, Da, Count, InnerTypeDestructor)                                           \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f = $SUCCESS;                                                                                              \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (da->_data + --da->_size);                                                         \
			}                                                                                                          \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_delete_back_4(da, f, c, Da, Count, InnerTypeDestructor, ITDArgs)                                  \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f = $SUCCESS;                                                                                              \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (da->_data + --da->_size, ark_pp_unwrap ITDArgs);                                  \
			}                                                                                                          \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

/*
 * `ark_darray_delete_front`
 */
#define __ark_darray_delete_front_2(da, f, c, Da, Count)                                                               \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f = $SUCCESS;                                                                                              \
			ARK_MEMMOVE (da->_data, da->_data + c, (da->_size - c) * ark_darray_elem_szof (da));                       \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_delete_front_3(da, f, c, Da, Count, InnerTypeDestructor)                                          \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f = $SUCCESS;                                                                                              \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (da->_data + i);                                                                   \
			}                                                                                                          \
			ARK_MEMMOVE (da->_data, da->_data + c, (da->_size - c) * ark_darray_elem_szof (da));                       \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

#define __ark_darray_delete_front_4(da, f, c, Da, Count, InnerTypeDestructor, ITDArgs)                                 \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		fault f	 = $NOP;                                                                                               \
		sz	  c	 = Count;                                                                                              \
		$likely (da->_size >= c) {                                                                                     \
			f = $SUCCESS;                                                                                              \
			$for (i, c) {                                                                                              \
				InnerTypeDestructor (da->_data + i, ark_pp_unwrap ITDArgs);                                            \
			}                                                                                                          \
			ARK_MEMMOVE (da->_data, da->_data + c, (da->_size - c) * ark_darray_elem_szof (da));                       \
			da->_size -= c;                                                                                            \
		}                                                                                                              \
		(f == $SUCCESS) ? $SUCCESS : ark_fault (ARK_DARRAY_POP_OVERFLOW);                                              \
	})

/*
 * `ark_darray_delete`
 */

#define __ark_darray_delete_2(da, f, at, Da, At)                                                                       \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		sz	  at = At;                                                                                                 \
		fault f	 = ark_darray_check_bounds (ark_darray_ref (da), at);                                                  \
		ark_expect_on_success (f) {                                                                                    \
			ARK_MEMMOVE (da->_data + at, da->_data + at + 1, (da->_size - at - 1) * ark_darray_elem_szof (Da));        \
			da->_size--;                                                                                               \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_delete_3(da, f, at, Da, At, InnerTypeDestructor)                                                  \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		sz	  at = At;                                                                                                 \
		fault f	 = ark_darray_check_bounds (ark_darray_ref (da), at);                                                  \
		ark_expect_on_success (f) {                                                                                    \
			InnerTypeDestructor ((da->_data + at));                                                                    \
			ARK_MEMMOVE (da->_data + at, da->_data + at + 1, (da->_size - at - 1) * ark_darray_elem_szof (Da));        \
			da->_size--;                                                                                               \
		}                                                                                                              \
		f;                                                                                                             \
	})

#define __ark_darray_delete_4(da, f, at, Da, At, InnerTypeDestructor, ITDArgs)                                         \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		sz	  at = At;                                                                                                 \
		fault f	 = ark_darray_check_bounds (ark_darray_ref (da), at);                                                  \
		ark_expect_on_success (f) {                                                                                    \
			InnerTypeDestructor ((da->_data + at), ark_pp_unwrap ITDArgs);                                             \
			ARK_MEMMOVE (da->_data + at, da->_data + at + 1, (da->_size - at - 1) * ark_darray_elem_szof (Da));        \
			da->_size--;                                                                                               \
		}                                                                                                              \
		f;                                                                                                             \
	})

/*
 * `ark_darray_get`
 */
#define __ark_darray_get_(da, i, x, Da, Idx)                                                                           \
	({                                                                                                                 \
		auto da										   = Da;                                                           \
		SZ	 i										   = Idx;                                                          \
		ark_expect (ELEMENT, ark_darray_typeof (da)) x = {.unwrap = {}, ._fault = $NOP};                               \
		if (i >= 0 && i < da->_size) {                                                                                 \
			x.unwrap = da->_data[i];                                                                                   \
			x._fault = $SUCCESS;                                                                                       \
		} else {                                                                                                       \
			x = ark_unexpected (                                                                                       \
				ELEMENT, ARK_DARRAY_INDEX_OUT_OF_BOUNDS, "da->_size = %ld but index = %ld", da->_size, i               \
			);                                                                                                         \
		}                                                                                                              \
		x;                                                                                                             \
	})

/*
 * `ark_darray_getref`
 */
#define __ark_darray_getref_(da, i, Da, Idx)                                                                           \
	({                                                                                                                 \
		auto  da = Da;                                                                                                 \
		sz	  i	 = Idx;                                                                                                \
		fault f	 = $NOP;                                                                                               \
		if (i > 0 && i < da->_size) {                                                                                  \
			f = $SUCCESS;                                                                                              \
		};                                                                                                             \
		(f == $SUCCESS) ? ark_expected (ARK_POINTER, da->_data + i)                                                    \
						: ark_unexpected (ARK_POINTER, ARK_DARRAY_INDEX_OUT_OF_BOUNDS);                                \
	})

/*
 * `ark_darray_view`
 */
#define __ark_darray_view_1(Da) ark_make_view ((Da)->_data, (Da)->_size, ark_darray_elem_szof (Da))

#define __ark_darray_view_2(Da, Sz)                                                                                    \
	({                                                                                                                 \
		sz __sz_ = (Sz);                                                                                               \
		$assert_internal ((Da)->_size >= __sz_, "ark_darray_view: " #Da "->_size < " #Sz "");                          \
		ark_make_view ((Da)->_data, (Da)->_size, ark_darray_elem_szof (Da));                                           \
	})

/*
 * `ark_darray_slice`
 */
#define __ark_darray_slice_2(da, Typename, Da)                                                                         \
	({                                                                                                                 \
		auto da = (Da);                                                                                                \
		$static_assert ($typematch (ark_darray_typeof (da), Typename));                                                \
		ark_make_slice (Typename, Da->_data, Da->_size, 0, da->_size - 1);                                             \
	})

#define __ark_darray_slice_4(da, Typename, Da, Begin, End)                                                             \
	({                                                                                                                 \
		auto da = (Da);                                                                                                \
		$static_assert ($typematch (ark_darray_typeof (da), Typename));                                                \
		ark_make_slice (Typename, Da->_data, Da->_size, Begin, End);                                                   \
	})

ARKAPI __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (ark_allocator allocator_, sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

__decl_static_inline__ __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (ark_allocator allocator_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	return ark_make_darray_fn (allocator_, ARK_DARRAY_INIT_CAPACITY, hdr_sz_, elem_sz_, alignment_);
}

__decl_static_inline__ __decl_overloadable__ __decl_nodiscard__ ark_darray_expect
ark_make_darray_fn (sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	return ark_make_darray_fn (ARK_DARRAY_ALLOCATOR, capacity_, hdr_sz_, elem_sz_, alignment_);
}

ARKAPI __decl_nodiscard__ fault ark_darray_reserve_fn (
	ark_darray* __noalias__ da_, sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault
ark_darray_shrink_to_fit_fn (ark_darray* __noalias__ da_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault ark_darray_grow (
	ark_darray* __noalias__ da_, sz extra_, f64 grow_factor_num_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault ark_darray_vappend_back_fn (
	ark_darray* __noalias__ da_,
	ark_slice* __noalias__	srcs_,
	sz						count_,
	bool					grow_,
	sz						hdr_sz_,
	sz						elem_sz_,
	sz						alignment_
) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault ark_darray_vappend_front_fn (
	ark_darray* __noalias__ da_,
	ark_slice* __noalias__	srcs_,
	sz						count_,
	bool					grow_,
	sz						hdr_sz_,
	sz						elem_sz_,
	sz						alignment_
) __attr_noexcept__;

ARKAPI __decl_nodiscard__ ark_darray_expect
ark_darray_pop_back_fn (ark_darray* __noalias__ da_, sz hdr_sz_, sz elem_sz_, sz alignment_) __attr_noexcept__;

ARKAPI __decl_nodiscard__ fault ark_darray_insert_fn (
	ark_darray* da_, sz at_, U0* __noalias__ value_, bool grow_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;


ARKAPI __decl_overloadable__ __decl_nodiscard__ fault ark_darray_check_bounds (
	ark_darray* da_, U0* start_, U0* end_, sz* tail_elems_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;

ARKAPI __decl_overloadable__ __decl_nodiscard__ fault
ark_darray_check_bounds (ark_darray* da_, SZ at_) __attr_noexcept__;

ARKAPI ark_expect (ARK_DARRAY_VIEW, ark_view) ark_darray_slice_fn (
	ark_darray* __noalias__ da_, U0* start_, U0* end_, sz hdr_sz_, sz elem_sz_, sz alignment_
) __attr_noexcept__;

__decl_static_inline__ u0 ark_darray_cleanup (u0* __nullable__ da_) {
	ark_darray da = *ark_bit_cast (ark_darray*, da_);
	if (da_ && da) ark_allocator_dealloc (da);
}

ARK_END

#endif /* ARKLIB_COLLECTIONS_DARRAY_H_ */
