#ifndef ARKLIB_GLOBALS_DARRAY_H_
#define ARKLIB_GLOBALS_DARRAY_H_

#import "interfaces/arkallocator_interface.h"

#ifndef ARK_DARRAY_ALLOCATOR
	#define ARK_DARRAY_ALLOCATOR ark_libc_allocator ()
#endif

#ifndef ARK_DARRAY_INIT_CAPACITY
	#define ARK_DARRAY_INIT_CAPACITY 16LU
#endif

#ifndef ARK_DARRAY_GROWTH_FACTOR
	#define ARK_DARRAY_GROWTH_FACTOR 2
#endif

#endif /* ARKLIB_GLOBALS_DARRAY_H_ */
