#ifndef ARKLIB_GLOBALS_MONOTONIC_BUFFER
#define ARKLIB_GLOBALS_MONOTONIC_BUFFER

#ifdef ARK_NAMESPACE
	#define MONOTONIC_BUFFER_ALLOCATOR ARK_MONOTONIC_BUFFER_ALLOCATOR
	#define monotonic_buffer		   ark_monotonic_buffer
	#define monotonic_buffer_alloc	   ark_monotonic_buffer_alloc
	#define monotonic_buffer_reset	   ark_monotonic_buffer_reset
	#define monotonic_buffer_rewind	   ark_monotonic_buffer_rewind
#endif

#ifndef ARK_MONOTONIC_BUFFER_INIT_CAPACITY
	#define ARK_MONOTONIC_BUFFER_INIT_CAPACITY KiB (4)
#endif

#endif /* ARKLIB_GLOBALS_MONOTONIC_BUFFER */
