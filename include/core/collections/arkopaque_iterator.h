#ifndef ARKLIB_COLLECTIONS_OPAQUE_ITERATOR
#define ARKLIB_COLLECTIONS_OPAQUE_ITERATOR

#import "arkdefs.h"

ARK_BEGIN

ARK_CLASS (ark_opaque_iterator) {
	u0* __nonnull__ _begin;
	u0* __nonnull__ _end;
	u0* __nonnull__ _current;
	sz				_elem_sz;
};

ARK_END

#endif /* ARKLIB_COLLECTIONS_OPAQUE_ITERATOR */
