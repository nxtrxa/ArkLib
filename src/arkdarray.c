#import "collections/arkdarray.h"

#import "arkutils.h"
#import "stdckdint.h"

ARK_BEGIN

#define dataof(Da)		((u8*)(*(Da)) + hdr_sz_)
#define data_at(Da, At) (dataof (Da) + ((At) * elem_sz_))

static constexpr sz min_init_growth_step = 4;
static constexpr sz grow_factor_den		 = 2;

ARKINTERNAL __decl_nodiscard__ __decl_inline__ sz
next_capacity (sz current_, sz needed_, sz grow_factor_num_) __attr_noexcept__ {
	sz next_capacity;

	$unlikely (current_ == 0) {
		next_capacity = min_init_growth_step;
	} else if (ckd_mul (&next_capacity, current_, grow_factor_num_)) {
		next_capacity = needed_;
	} else {
		next_capacity /= grow_factor_den;
	}

	return (next_capacity >= needed_) ? next_capacity : needed_;
}

ARKEXPORT __decl_overloadable__ ark_darray_expect
ark_make_darray_fn (ark_allocator allocator_, sz capacity_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	$assert_internal (ark_math_is_pow2 (alignment_) && "alignment must be a power of 2");
	$assert_internal (elem_sz_ > 0 && "invalid element size");

	sz alloc_sz;

	if (!ark_calc_alloc_size (&alloc_sz, hdr_sz_, capacity_, elem_sz_, alignment_)) {
		return ark_unexpected (xda, ARK_DARRAY_ARITHMETIC_OVERFLOW, "allocation size overflows size_t");
	}

	ark_darray da = ark_allocator_alloc (allocator_, alloc_sz, alignment_);
	if (!da) {
		return ark_unexpected (xda, ARK_DARRAY_OUT_OF_MEMORY, "allocation failed");
	}

	da->_allocator = allocator_;
	da->_capacity  = capacity_;
	da->_size	   = 0;
	return ark_expected (xda, (u0*)da);
}

ARKEXPORT fault
ark_darray_reserve_fn (ark_darray* __noalias__ da_, sz expec_cap_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	$unlikely ((*da_)->_capacity >= expec_cap_) return $SUCCESS;

	sz old_bytes, new_bytes;

	old_bytes = ark_math_align_down (hdr_sz_ + ((*da_)->_capacity * elem_sz_), alignment_);

	if (!ark_calc_alloc_size (&new_bytes, hdr_sz_, expec_cap_, elem_sz_, alignment_)) {
		return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW);
	}

	ark_allocator_realloc ((*da_), old_bytes, new_bytes, alignment_);

	if (!(*da_)) {
		return ark_fault (ARK_DARRAY_OUT_OF_MEMORY);
	}

	(*da_)->_capacity = expec_cap_;
	return $SUCCESS;
}

ARKEXPORT fault ark_darray_shrink_to_fit_fn (ark_darray* __noalias__ da_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	if ((*da_)->_size == (*da_)->_capacity) return $SUCCESS;

	sz old_bytes = ark_math_align_down (hdr_sz_ + ((*da_)->_capacity * elem_sz_), alignment_);
	sz new_bytes = ark_math_align_down (hdr_sz_ + ((*da_)->_size * elem_sz_), alignment_);

	ark_allocator_realloc ((*da_), old_bytes, new_bytes, alignment_);
	if (!(*da_)) ark_fault (ARK_DARRAY_OUT_OF_MEMORY);

	(*da_)->_capacity = (*da_)->_size;
	return $SUCCESS;
}

ARKEXPORT fault
ark_darray_grow (ark_darray* __noalias__ da_, sz extra_, f64 grow_factor_num_, sz hdr_sz_, sz elem_sz_, sz alignment_) {
	sz needed;

	if (ckd_add (&needed, (*da_)->_size, extra_)) {
		return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW);
	}

	return ark_darray_reserve_fn (
		da_, next_capacity ((*da_)->_capacity, needed, grow_factor_num_), hdr_sz_, elem_sz_, alignment_
	);
}

ARKEXPORT fault ark_darray_vappend_back_fn (
	ark_darray* __noalias__ da_,
	ark_slice* __noalias__	srcs_,
	sz						count_,
	bool					grow_,
	sz						hdr_sz_,
	sz						elem_sz_,
	sz						alignment_
) {

	if (grow_) {
		sz extra = 0;
		sz needed;
		$for (i, count_) {
			$likely (srcs_[i]._data && srcs_[i]._size) {
				$unlikely (ckd_add (&extra, extra, srcs_[i]._size))
					return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW, "count of elements overflows size_t");
				$assert_internal (
					!ark_buffers_overlap (dataof (da_), (*da_)->_size, srcs_[i]._data, srcs_[i]._size),
					"to append an overlap buffer use `ark_darray_move`"
				);
			}
		}
		if (extra == 0) return $SUCCESS;

		$unlikely (ckd_add (&needed, (*da_)->_size, extra)) return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW);

		if (needed > (*da_)->_capacity) {
			ark_propagate_fault (
				ark_darray_grow (da_, extra, arkstd_darray_growth_factor (), hdr_sz_, elem_sz_, alignment_)
			);
		}
	}

	$for (i, count_) {
		$likely (srcs_[i]._data && srcs_[i]._size) {
			ARK_MEMCPY (data_at (da_, (*da_)->_size), srcs_[i]._data, elem_sz_ * srcs_[i]._size);
			(*da_)->_size += srcs_[i]._size;
		}
	}

	return $SUCCESS;
}

ARKEXPORT fault ark_darray_vappend_front_fn (
	ark_darray* __noalias__ da_,
	ark_slice* __noalias__	srcs_,
	sz						count_,
	bool					grow_,
	sz						hdr_sz_,
	sz						elem_sz_,
	sz						alignment_
) {

	sz extra = 0;
	sz needed;


	$for (i, count_) {
		$likely (srcs_[i]._data && srcs_[i]._size) {
			$unlikely (ckd_add (&extra, extra, srcs_[i]._size))
				return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW, "sources size overflows size_t");
			$assert_internal (
				!ark_buffers_overlap (
					dataof (da_), ((*da_)->_size * elem_sz_), srcs_[i]._data, (srcs_[i]._size * elem_sz_)
				),
				"to append an overlap buffer use `ark_darray_move`"
			);
		}
	}

	if (extra == 0) return $SUCCESS;

	if (grow_) {
		$unlikely (ckd_add (&needed, (*da_)->_size, extra)) return ark_fault (ARK_DARRAY_ARITHMETIC_OVERFLOW);
		if (needed > (*da_)->_capacity) {
			ark_propagate_fault (
				ark_darray_grow (da_, extra, arkstd_darray_growth_factor (), hdr_sz_, elem_sz_, alignment_)
			);
		}
	}

	ARK_MEMMOVE (data_at (da_, extra), (*da_)->_data, (*da_)->_size * elem_sz_);

	sz offset = 0;
	$for (i, count_) {
		$likely (srcs_[i]._data && srcs_[i]._size) {
			ARK_MEMCPY (data_at (da_, offset), srcs_[i]._data, srcs_[i]._size * elem_sz_);
			offset += srcs_[i]._size;
		}
	}

	(*da_)->_size += extra;

	return $SUCCESS;
}

ARKEXPORT fault ark_darray_insert_fn (
	ark_darray* __noalias__ da_, sz at_, U0* __noalias__ value_, bool grow_, sz hdr_sz_, sz elem_sz_, sz alignment_
) {
	$assert_internal (*da_, "darray is null");
	$assert_internal ((*da_)->_size <= (*da_)->_capacity, "darray invariant broken: size > capacity");

	$unlikely (at_ > (*da_)->_size)
		return ark_fault (ARK_DARRAY_INDEX_OUT_OF_BOUNDS, "index is greater than darray size");

	$unlikely ((*da_)->_size == (*da_)->_capacity) {
		if (!grow_) return ark_fault (ARK_DARRAY_IS_FULL);
		ark_propagate_fault (ark_darray_grow (da_, 1, arkstd_darray_growth_factor (), hdr_sz_, elem_sz_, alignment_));
	}

	if (at_ == 0) {
		ARK_MEMMOVE (data_at (da_, 1), (*da_)->_data, (*da_)->_size * elem_sz_);
		ARK_MEMCPY ((*da_)->_data, value_, elem_sz_);
		(*da_)->_size++;
		return $SUCCESS;
	} else if (at_ == (*da_)->_size) {
		ARK_MEMCPY (data_at (da_, (*da_)->_size), value_, elem_sz_);
		(*da_)->_size++;
		return $SUCCESS;
	} else {
		u0* pos = data_at (da_, at_);
		ARK_MEMMOVE (data_at (da_, at_ + 1), data_at (da_, at_), ((*da_)->_size - at_) * elem_sz_);
		ARK_MEMCPY (pos, value_, elem_sz_);
		(*da_)->_size++;
		return $SUCCESS;
	}
}


ARKEXPORT __decl_overloadable__ fault ark_darray_check_bounds (
	ark_darray* __nonnull__ da_,
	U0* __nonnull__			begin_,
	U0* __nonnull__			end_,
	sz*						tail_elems_,
	sz						hdr_sz_,
	sz						elem_sz_,
	sz __decl_unused__		alignment_
) {
	$assert_internal (da_ && *da_ && begin_ && end_, "nullptr");
	$assert_internal (begin_ <= end_, "BEGIN must be smaller than END");
	U0* begin = data_at (da_, 0);
	U0* end	  = data_at (da_, (*da_)->_size);
	$likely (begin <= begin_ && end > begin_ && begin <= end_ && end > end_) {
		*tail_elems_ = (sz)(end - end_) / elem_sz_;
		return $SUCCESS;
	} else {
		return ark_fault (ARK_DARRAY_OUT_OF_BOUNDS_ACCESS);
	}
}

ARKEXPORT __decl_overloadable__ fault ark_darray_check_bounds (ark_darray* __nonnull__ da_, SZ at_) {
	$assert_internal (da_ && *da_, "nullptr");
	$assert_internal (at_ >= 0, "negative index");
	$unlikely ((*da_)->_size == 0) return ark_fault (ARK_DARRAY_IS_EMPTY);
	$unlikely (at_ < 0 || at_ >= (*da_)->_size)
		return ark_fault (
			ARK_DARRAY_INDEX_OUT_OF_BOUNDS, "darray's size is %lld but index is %lld", (*da_)->_size, at_
		);
	return $SUCCESS;
}

ARK_END
