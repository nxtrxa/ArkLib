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

#define ARK_IS_C_ARRAY(Expr) $typeswitch (&(Expr), typeof (*(Expr)) (*)[] : true, default : false)

#define ARK_CARRAY_SIZEOF(CArray_) (sz) (sizeof (CArray_) / sizeof (*(CArray_)))

/* Dynamic Object Size Retrieval */
#define ark_get_objsz ARK_OBJECT_SIZE

#define ark_get_dynamic_objsz ARK_DYNAMIC_OBJECT_SIZE


ARK_END

#endif /* ARK_INTERNALS_BITS_H_ */
