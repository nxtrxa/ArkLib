#include "allocators/arklibc_allocator.h"

ARK_BEGIN

ARKEXPORT const ark_allocator_vtable ark_libc_allocator_vtable = {
	._alloc	  = ark_libc_alloc,
	._realloc = ark_libc_realloc,
	._dealloc = ark_libc_dealloc,
	._type	  = ARK_DYNAMIC_ALLOCATOR,
};

ARKXWEAK u0* ark_libc_alloc (u0*, sz size_, sz alignment_) {
	$assert_internal (ark_math_is_pow2 (alignment_) && "alignment must be a power of 2");
	if (!size_) return nullptr;
	if (alignment_ <= ARK_MATH_MAX_ALIGN) {
		return ARK_MALLOC (size_);
	} else {
		return ARK_ALIGNED_ALLOC (alignment_, size_);
	}
}

ARKXWEAK u0* ark_libc_realloc (u0*, u0* ptr_, sz old_sz_, sz new_sz_, sz alignment_) {
	$assert_internal (ark_math_is_pow2 (alignment_) && "alignment must be a power of 2");
	if (!ptr_) {
		return ark_libc_alloc (nullptr, new_sz_, alignment_);
	}
	if (!new_sz_) {
		ark_dealloc (ptr_);
		return nullptr;
	}

	u0* nptr = nullptr;
	$likely (alignment_ <= ARK_MATH_MAX_ALIGN) {
		nptr = ARK_REALLOC (ptr_, new_sz_);
		ARK_DCHECK (!nptr, { ARK_WARN ("realloc failed"); })
		return nptr;
	} else {
		nptr = ARK_ALIGNED_ALLOC (alignment_, new_sz_);
		ARK_DCHECK (!nptr, { ARK_WARN ("realloc failed"); })
		ARK_MEMCPY (nptr, ptr_, ark_math_min (old_sz_, new_sz_));
		ark_dealloc (ptr_);
		return nptr;
	}
}

ARKXWEAK u0 ark_libc_dealloc (u0*, u0* __restrict__ ptr_) {
	ARK_DCHECK (!ptr_, {
		ARK_WARN ("passed nullptr");
		return;
	})
	ark_dealloc (ptr_);
	ptr_ = nullptr;
}

ARK_END
