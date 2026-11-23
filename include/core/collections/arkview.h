#ifndef ARK_COLLECTIONS_VIEW_H_
#define ARK_COLLECTIONS_VIEW_H_

#import "arkdefs.h"

ARK_CLASS (ark_view) {
	u0* _src;
	sz	_count;
	sz	_elem_sz;
};

#define ark_make_view(...) ark_pp_concat (ark_make_view_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_make_view_1(Src)                                                                                           \
	(ark_view) {                                                                                                       \
		._src = (Src), ._count = countof (Src), ._elem_sz = sizeof (*(Src))                                            \
	}

#define ark_make_view_2(Src, Count)                                                                                    \
	(ark_view) {                                                                                                       \
		._src = (Src), ._count = (Count), ._elem_sz = sizeof (*(Src))                                                  \
	}

#define ark_make_view_3(Src, Count, ElemSz)                                                                            \
	(ark_view) {                                                                                                       \
		._src = (Src), ._count = (Count), ._elem_sz = (ElemSz)                                                         \
	}

#define ark_view_ref(View) ark_bit_cast (ark_view*, &(View))

#endif /* ARK_COLLECTIONS_VIEW_H_ */
