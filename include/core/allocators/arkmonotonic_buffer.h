/*
 * Copyright (c) 2026 Notrya A. ad' avlis. All Rights Reserved.
 *
 *                      ARKLIB MONOTONIC_BUFFER ALLOCATOR
 *
 * ARK_MONOTONIC_BUFFER implements a bump allocator that yields
 * a stack allocated buffer.
 *
 */

#ifndef ARKLIB_ALLOCATORS_MONOTONIC_BUFFER_H_
#define ARKLIB_ALLOCATORS_MONOTONIC_BUFFER_H_

#import "globals/arkmonotonic_buffer.h"
#import "interfaces/arkallocator_interface.h"


ARK_BEGIN

ARK_INTERNAL_CLASS (monotonic_buffer) {
	u8* begin;
	u8* end;
	u8* curr;
};

ARK_INTERNAL_CLASS (monotonic_buffer_scope) {
	ark_internal_class (monotonic_buffer) * mbuff;
	sz mark;
};

ARKAPI const ark_allocator_vtable ark_monotonic_buffer_allocator_vtable;

__decl_const__ __decl_nodiscard__ __decl_static_inline__ ark_allocator
ark_monotonic_buffer_allocator (ark_internal_class (monotonic_buffer) * _mbuff) __attr_noexcept__ {
	return (ark_allocator) {
		._ctx  = _mbuff,
		._vptr = &ark_monotonic_buffer_allocator_vtable,
	};
}

#define ark_monotonic_buffer_pointer(Name) ark_pp_concat (Name, _buffer)

#define ark_monotonic_buffer(...) ark_pp_concat (__ark_monotonic_buffer_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define __ark_monotonic_buffer_1(Name) __ark_monotonic_buffer_2 (Name, ARK_MONOTONIC_BUFFER_INIT_CAPACITY)

#define __ark_monotonic_buffer_2(Name, Cap)                                                                            \
	alignas (max_align_t) u8 ark_monotonic_buffer_pointer (Name)[Cap];                                                 \
	ark_asan_poison_mem (ark_monotonic_buffer_pointer (Name), sizeof (ark_monotonic_buffer_pointer (Name)));           \
	ark_internal_class (monotonic_buffer)* Name = (&(ark_internal_class (monotonic_buffer)) {                          \
		.begin = ark_monotonic_buffer_pointer (Name),                                                                  \
		.curr  = ark_monotonic_buffer_pointer (Name),                                                                  \
		.end   = ark_monotonic_buffer_pointer (Name) + sizeof (ark_monotonic_buffer_pointer (Name)),                   \
	})

#define __ark_monotonic_buffer_3(Name, Cap, Align)                                                                     \
	$static_assert (ark_math_is_pow2 (Align) && Align > 0, "ALIGN must be a non-zero power of 2");                     \
	alignas (Align) u8 ark_monotonic_buffer_pointer (Name)[Cap];                                                       \
	ark_asan_poison_mem (ark_monotonic_buffer_pointer (Name), sizeof (ark_monotonic_buffer_pointer (Name)));           \
	ark_internal_class (monotonic_buffer)* Name = (&(ark_internal_class (monotonic_buffer)) {                          \
		.begin = ark_monotonic_buffer_pointer (Name),                                                                  \
		.curr  = ark_monotonic_buffer_pointer (Name),                                                                  \
		.end   = ark_monotonic_buffer_pointer (Name) + sizeof (ark_monotonic_buffer_pointer (Name)),                   \
	})

#define ark_monotonic_buffer_scope(MBuff)                                                                              \
	for (ark_internal_class (monotonic_buffer_scope) __mbs_                                                            \
			 __attr_cleanup__ (ark_monotonic_buffer_scope_end) = ark_monotonic_buffer_scope_begin (MBuff),             \
							  *__once_						   = &__mbs_;                                              \
		 __once_;                                                                                                      \
		 __once_ = nullptr)

ARKAPI __decl_malloc__ __decl_nodiscard__ u0* __nullable__ ark_monotonic_buffer_alloc (
	ark_internal_class (monotonic_buffer) * __nonnull__ _ctx, sz _alloc_sz, sz _alignment
) __attr_alloc_params__ (2, 3);

ARKAPI u0 ark_monotonic_buffer_reset (ark_internal_class (monotonic_buffer) * __nonnull__ _mbuff);

ARKAPI u0 ark_monotonic_buffer_rewind (ark_internal_class (monotonic_buffer) * __nonnull__ _mbuff, sz _mark);

ARKAPI ptrdiff_t ark_monotonic_buffer_mark (ark_internal_class (monotonic_buffer) * __nonnull__ _mbuff);

__decl_static_inline__ ark_internal_class (monotonic_buffer_scope) ark_monotonic_buffer_scope_begin (
	ark_internal_class (monotonic_buffer) * __nonnull__ _mbuff
) {
	return (ark_internal_class (monotonic_buffer_scope)) {
		.mbuff = _mbuff,
		.mark  = ark_monotonic_buffer_mark (_mbuff),
	};
}

__decl_static_inline__ u0
ark_monotonic_buffer_scope_end (ark_internal_class (monotonic_buffer_scope) * __nonnull__ _mbs) {
	ark_monotonic_buffer_rewind (_mbs->mbuff, _mbs->mark);
}

ARK_END

#endif /* ARKLIB_ALLOCATORS_MONOTONIC_BUFFER_H_ */
