#ifndef ARKLIB_GLOBALS_STRINGS_H_
#define ARKLIB_GLOBALS_STRINGS_H_

#import "interfaces/arkallocator_interface.h"

#ifndef ARK_STRING_ALLOCATOR
	#define ARK_STRING_ALLOCATOR ark_libc_allocator ()
#endif

#ifndef ARK_STRING_INIT_CAPACITY
	#define ARK_STRING_INIT_CAPACITY 16
#endif

#endif /* ARKLIB_GLOBALS_STRINGS_H_ */
