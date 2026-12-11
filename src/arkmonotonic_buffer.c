#import "allocators/arkmonotonic_buffer.h"

#import "io/arkprint.h"

ARK_BEGIN

ARKINTERNAL u0* __alloc_ (u0* _ctx, sz _alloc_sz, sz _alignment) {
	return ark_monotonic_buffer_alloc (_ctx, _alloc_sz, _alignment);
}

ARKINTERNAL u0 __reset_ (u0* _ctx) {
	ark_monotonic_buffer_reset (_ctx);
}

ARKINTERNAL u0 __rewind_ (u0* _ctx, sz _mark) {
	ark_monotonic_buffer_rewind (_ctx, _mark);
}

ARKEXPORT const ark_allocator_vtable ark_monotonic_buffer_allocator_vtable = {
	._alloc	 = __alloc_,
	._reset	 = __reset_,
	._rewind = __rewind_,
	._type	 = ARK_STATIC_ALLOCATOR,
};

ARKEXPORT u0* ark_monotonic_buffer_alloc (
	ark_internal_class (monotonic_buffer) * __noalias__ _mbuff, sz _alloc_sz, sz _alignment
) __attr_alloc_params__ (2, 3) {
	$assert_internal (_alignment > 0, "alignment must be greater than 0");
	$assert_internal (ark_math_is_pow2 (_alignment), "alignment must be a power of 2");


	if (_alloc_sz <= 0) return _mbuff->curr;

	ptrdiff_t padd	 = ark_math_align_up ((ptrdiff_t)_mbuff->curr, _alignment);
	ptrdiff_t remain = (ptrdiff_t)(_mbuff->end - _mbuff->curr);

	if (padd > remain || _alloc_sz > remain - padd) return nullptr;

	u0* ptr = _mbuff->curr + padd;
	ark_asan_unpoison_mem (ptr, _alloc_sz);
	_mbuff->curr += _alloc_sz + padd;
	return ptr;
}

ARKEXPORT u0 ark_monotonic_buffer_reset (ark_internal_class (monotonic_buffer) * _mbuff) {
	_mbuff->curr = _mbuff->begin;
	ark_asan_poison_mem (_mbuff->begin, (ptrdiff_t)(_mbuff->end - _mbuff->begin));
}

ARKEXPORT u0 ark_monotonic_buffer_rewind (ark_internal_class (monotonic_buffer) * _mbuff, sz _mark) {
	$assert_internal (_mark <= (ptrdiff_t)(_mbuff->curr - _mbuff->begin));
	_mbuff->curr = _mbuff->begin + _mark;
	ark_asan_poison_mem (_mbuff->curr, (ptrdiff_t)(_mbuff->end - _mbuff->curr));
}

ARKEXPORT ptrdiff_t ark_monotonic_buffer_mark (ark_internal_class (monotonic_buffer) * _mbuff) {
	return (ptrdiff_t)(_mbuff->curr - _mbuff->begin);
}

ARK_END
