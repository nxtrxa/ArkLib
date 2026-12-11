#ifndef ARK_COLLECTIONS_slice_H_
#define ARK_COLLECTIONS_slice_H_

#include "arkdefs.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	#define slice		ark_slice
	#define make_slice	ark_make_slice
	#define slice_front ark_slice_front
	#define slice_back	ark_slice_back
	#define slice_begin ark_slice_begin
	#define slice_end	ark_slice_end
	#define slice_at	ark_slice_at
#endif

#define ark_slice_t(Typename) struct ark_pp_concat (Typename, _slice)

#define ark_slice(Typename)                                                                                            \
	ark_slice_t (Typename) {                                                                                           \
		sz					  _size;                                                                                   \
		const Typename* _data __attr_counted_by__ (_size);                                                             \
	}

typedef ark_slice (u0_p) ark_slice;

#define ark_slice_ref(Slice) ark_bit_cast (ark_slice*, &(Slice))

#define ark_slice_front(Slice) (Slice)._data[0]
#define ark_slice_back(Slice) ((Slice)._data[(Slice)._size ? (Slice)._size - 1 : 0]

#define ark_slice_begin(Slice) (Slice)._data
#define ark_slice_end(Slice)   ((Slice)._data + (Slice)._size)

#define $in_slice(Slice)   ARK_DEF_IN_MACRO ((Slice), ark_slice)
#define $from_slice(Slice) ARK_DEF_IN_MACRO ((Slice), ark_slice)

#define ark_make_slice(...) ark_pp_concat (ark_make_slice_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_make_slice_2(Typename, Buffer)                                                                             \
	({                                                                                                                 \
		(ark_slice_t (Typename)) {                                                                                     \
			._data = (Buffer),                                                                                         \
			._size = countof (Buffer),                                                                                 \
		};                                                                                                             \
	})

#define ark_make_slice_3(Typename, Buffer, BufferSz)                                                                   \
	({                                                                                                                 \
		(ark_slice_t (Typename)) {                                                                                     \
			._data = (Buffer),                                                                                         \
			._size = (BufferSz),                                                                                       \
		};                                                                                                             \
	})

#define ark_make_slice_4(Typename, Buffer, BufferSz, LowerBound)                                                       \
	({                                                                                                                 \
		sz __buff_sz_	  = (BufferSz);                                                                                \
		sz __lower_bound_ = (LowerBound);                                                                              \
		(ark_slice_t (Typename)) {                                                                                     \
			._data = (Buffer) + __lower_bound_,                                                                        \
			._size = __buff_sz_ - __lower_bound_,                                                                      \
		};                                                                                                             \
	})

#define ark_make_slice_5(Typename, Buffer, BufferSz, LowerBound, UpperBound)                                           \
	({                                                                                                                 \
		sz __lower_bound_ = LowerBound;                                                                                \
		sz __upper_bound_ = UpperBound;                                                                                \
		sz __sliced_	  = __upper_bound_ - __lower_bound_;                                                           \
		$assert_internal (                                                                                             \
			__upper_bound_ < (BufferSz),                                                                               \
			"ark_make_slice: upper bound overflow buffer `" #Buffer "`.\n\tbuffer size is %ld but upper bound is %ld", \
			BufferSz,                                                                                                  \
			__upper_bound_                                                                                             \
		);                                                                                                             \
		(ark_slice_t (Typename)) {                                                                                     \
			._data = (Buffer) + __lower_bound_,                                                                        \
			._size = __sliced_,                                                                                        \
		};                                                                                                             \
	})

#define ark_slice_at(Sl_, Idx_)                                                                                        \
	({                                                                                                                 \
		sz	 __idx	  = Idx_;                                                                                          \
		auto __slice_ = (Sl_);                                                                                         \
		$assert_internal (__idx <= __slice_._size && "ark_slice_at: index out of bounds");                             \
		__slice_._data[__idx];                                                                                         \
	})

#define ark_slice_windows(...)                                                                                         \
	ark_pp_concat (__ark_slice_windows_, ark_pp_nargs (__VA_ARGS__)) (                                                 \
		ark_pp_unique_id (__range_), ark_pp_unique_id (__slice_), __VA_ARGS__                                          \
	)

#define ark_slice_vwindows(...)                                                                                        \
	__ark_slice_vwindows_ (ark_pp_unique_id (__range_), ark_pp_unique_id (__slice_), __VA_ARGS__)

/*
 *  ark_slice_windows
 */
#define __ark_slice_windows_3(r, sl, Window, Range, Slice)                                                             \
	for (usz r = (Range); r != 0;)                                                                                     \
		for (auto sl = (Slice); r != 0; r = 0)                                                                         \
			for (const typeof (*sl._data)* Window = sl._data;                                                          \
				 (sz)r <= sl._size && (const typeof (*sl._data)*)Window <= ark_slice_end (sl) - r;                     \
				 ++Window)

/*
 *  ark_slice_windows
 */
#define __ark_slice_windows_4(r, sl, Window, Range, Array, Length)                                                     \
	for (usz r = (Range); r != 0;)                                                                                     \
		for (struct {                                                                                                  \
				 sz					_size;                                                                             \
				 typeof (*(Array))* _data;                                                                             \
			 } sl = {(Length), (Array)};                                                                               \
			 r != 0;                                                                                                   \
			 r = 0)                                                                                                    \
			for (const typeof (*sl._data)* Window = sl._data;                                                          \
				 (sz)r <= sl._size && (const typeof (*sl._data)*)Window <= ark_slice_end (sl) - r;                     \
				 ++Window)

/*
 *  ark_slice_vwindows
 */
#define __ark_slice_vwindows_(r, sl, Window, Range, Args)                                                              \
	for (usz r = (Range); r != 0;)                                                                                     \
		for (typeof (ark_pp_va_argn (1) (ark_pp_unwrap Args)) arr[ark_pp_nargs (ark_pp_unwrap Args)]                   \
			 = {ark_pp_unwrap Args};                                                                                   \
			 r != 0;                                                                                                   \
			 r = 0)                                                                                                    \
			for (const typeof (*arr)* Window = arr;                                                                    \
				 r <= countof (arr) && (const typeof (*arr)*)Window <= arr + countof (arr) - r;                        \
				 ++Window)

ARK_END

#endif /* ARK_COLLECTIONS_slice_H_ */
