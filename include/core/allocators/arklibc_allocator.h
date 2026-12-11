/*
 * Copyright (c) 2026 Notrya A. ad' Avlis. All Rights Reserved.
 *
 *              ARKLIB LIBC_ALLOCATOR
 *
 *  ARK_LIBC_ALLOCATOR implements wrappers for standard MALLOC, REALLOC and FREE,
 *  or if supported, the bultin versions of these.
 *
 */

#ifndef ARK_LIBC_ALLOCATOR_H_
#define ARK_LIBC_ALLOCATOR_H_

#import "interfaces/arkallocator_interface.h"

ARK_BEGIN

ARKAPI const ark_allocator_vtable ark_libc_allocator_vtable;

__decl_const__ __decl_nodiscard__ __decl_static_inline__ ark_allocator ark_libc_allocator () __attr_noexcept__ {
	return (ark_allocator) {
		._vptr = &ark_libc_allocator_vtable,
	};
}

ARKOVERRIDABLE __decl_malloc__ __decl_nodiscard__ u0* __nullable__
ark_libc_alloc (u0*, sz size_, sz alignment_) __attr_alloc_params__ (2, 3);

ARKOVERRIDABLE __decl_realloc__ (ark_libc_alloc, 2) u0* __nullable__ ark_libc_realloc (
	u0*, u0* ptr_, sz old_sz_, sz new_sz_, sz alignment_
) __attr_alloc_params__ (4, 5);

ARKOVERRIDABLE u0 ark_libc_dealloc (u0*, u0* __restrict__ ptr_);

ARK_END

#endif /* ARK_LIBC_ALLOCATOR_H_ */
