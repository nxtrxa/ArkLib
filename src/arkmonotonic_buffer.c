#import "allocators/arkmonotonic_buffer.h"
#import "math/arkbits.h"

ARK_BEGIN

ARKEXPORT const ark_allocator_vtable ark_monotonic_buffer_allocator_vtable = {
	._alloc	 = (ark_alloc_fn_t)ark_monotonic_buffer_alloc,
	._reset	 = (ark_reset_fn_t)ark_monotonic_buffer_reset,
	._rewind = (ark_rewind_fn_t)ark_monotonic_buffer_rewind,
	._type	 = ARK_STATIC_ALLOCATOR,
};

ARKXWEAK sz ark_monotonic_buffer_init_capacity () {
	return KiB (4);
}

ARKEXPORT u0* ark_monotonic_buffer_alloc (
	ark_internal_class (monotonic_buffer) * __noalias__ ctx_, sz alloc_sz_, sz alignment_
) __attr_alloc_params__ (2, 3) {
	$assert_internal (alignment_ > 0, "alignment must be greater than 0");
	$assert_internal (ark_math_is_pow2 (alignment_), "alignment must be a power of 2");

	if (!alloc_sz_) return nullptr;

	uintptr_t offset  = (uintptr_t)(ctx_->base + ctx_->used);
	sz		  aligned = ark_math_align_up (offset, alignment_);
	sz		  padd	  = aligned - offset;

	sz padded;
	if (ckd_add (&padded, alloc_sz_, padd)) return nullptr;

	if (ctx_->used + padded >= ctx_->capacity) return nullptr;

	u0* ptr		= ((u8*)offset + padd);
	ctx_->used += alloc_sz_;
	return ptr;
}

ARKEXPORT u0 ark_monotonic_buffer_reset (ark_internal_class (monotonic_buffer) * __noalias__ mbuff_) {
	mbuff_->used = 0;
}

ARKEXPORT u0 ark_monotonic_buffer_rewind (ark_internal_class (monotonic_buffer) * __noalias__ mbuff_, sz mark_) {
	if (mark_ >= mbuff_->used) mark_ = mbuff_->used;
	mbuff_->used = mark_;
}

ARK_END
