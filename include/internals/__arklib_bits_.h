#ifndef ARK_INTERNALS_BITS_H_
#define ARK_INTERNALS_BITS_H_

#import "__arklib_features_.h"

ARK_BEGIN

/* Size Units */
#if !defined(KiB) && !defined(MiB) && !defined(GiB)
	#define KiB(N_) ((u64)(N_) << 10)
	#define MiB(N_) ((u64)(N_) << 20)
	#define GiB(N_) ((u64)(N_) << 30)
#endif

#define ARK_IS_C_ARRAY(Ptr_) _Generic (&(Ptr_), typeof (*(Ptr_)) (*)[]: true, default: false)

#define ARK_CARRAY_SIZEOF(CArray_) (sz) (sizeof (CArray_) / sizeof (*(CArray_)))

/* Dynamic Object Size Retrieval */
#define ark_get_objsz(Obj_, Type_)                                                                                     \
	({                                                                                                                 \
		auto __obj_sz_ = ARK_OBJECT_SIZE (Obj_, Type_);                                                                \
		if (__obj_sz_ == (size_t)-1) ARK_PANIC ("failed to get dynamic object size.");                                 \
		__obj_sz_;                                                                                                     \
	})

#define ark_get_dynamic_objsz(Obj_, Type_)                                                                             \
	({                                                                                                                 \
		sz __obj_sz_ = ARK_DYNAMIC_OBJECT_SIZE (Obj_, Type_);                                                          \
		(__obj_sz_ != ((size_t)-1)) ? __obj_sz_                                                                        \
									: (sz)(ARK_WARN ("failed to get dynamic object size: %zu", (size_t)__obj_sz_));    \
	})


ARK_END

#endif /* ARK_INTERNALS_BITS_H_ */
