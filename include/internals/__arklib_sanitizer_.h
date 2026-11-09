#ifndef ARK_INTERNALS_SANITIZER_H_
#define ARK_INTERNALS_SANITIZER_H_

#import "__arklib_attributes_.h"
#import "__arklib_crt_.h"
#import "__arklib_types_.h"

ARK_BEGIN

/* Module Un-prefixed Aliases */
#ifdef ARK_NAMESPACE
	#define asan_poison_mem	  ark_asan_poison_mem
	#define asan_unpoison_mem ark_asan_unpoison_mem
	#define get_objsz		  ark_get_objsz
	#define get_dynamic_objsz ark_get_dynamic_objsz
#endif

/* Sanitizer Configuration Detection */
#if ARKLIB_HAS_FEATURE(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
	#define ARK_ASAN_ENABLE 1
#else
	#define ARK_ASAN_ENABLE 0
#endif

#if (ARKLIB_HAS_FEATURE(memory_sanitizer) && !defined(__native_client__)) || defined(__SANITIZE_MEMORY__)
	#define ARK_MSAN_ENABLE 1
#else
	#define ARK_MSAN_ENABLE 0
#endif

#if ARK_ASAN_ENABLE
	#import <sanitizer/asan_interface.h>
#endif

#if ARK_MSAN_ENABLE
	#import <sanitizer/msan_interface.h>
#endif


/* Memory Poisoning Inline Helpers */
__decl_static_inline__ u0 ark_asan_poison_mem (__decl_unused__ U0* __noalias__ mem_, __decl_unused__ sz sz_) {
#if ARK_ASAN_ENABLE
	ASAN_POISON_MEMORY_REGION (mem_, sz_);
#endif
#if ARK_MSAN_ENABLE
	__msan_poison (mem_, sz_);
#endif
}

__decl_static_inline__ u0 ark_asan_unpoison_mem (__decl_unused__ U0* __noalias__ mem_, __decl_unused__ sz sz_) {
#if ARK_ASAN_ENABLE
	ASAN_UNPOISON_MEMORY_REGION (mem_, sz_);
#endif
#if ARK_MSAN_ENABLE
	__msan_unpoison (mem_, sz_);
#endif
}

ARK_END

#endif /* ARK_INTERNALS_SANITIZER_H_ */
