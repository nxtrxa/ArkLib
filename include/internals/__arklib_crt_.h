#ifndef ARK_INTERNALS_CRT_H_
#define ARK_INTERNALS_CRT_H_

#import "__arklib_builtins_.h"

ARK_BEGIN

#ifndef ARK_MALLOC
	#if ARKLIB_HAS_BUILTIN(__builtin_malloc)
		#define ARK_MALLOC __builtin_malloc
	#else
		#define ARK_MALLOC malloc
	#endif
#endif

#ifndef ARK_ALIGNED_ALLOC
	#define ARK_ALIGNED_ALLOC aligned_alloc
#endif

#ifndef ARK_CALLOC
	#if ARKLIB_HAS_BUILTIN(__builtin_calloc)
		#define ARK_CALLOC __builtin_calloc
	#else
		#define ARK_CALLOC calloc
	#endif
#endif

#ifndef ARK_FREE
	#if ARKLIB_HAS_BUILTIN(__builtin_free)
		#define ARK_FREE __builtin_free
	#else
		#define ARK_FREE free
	#endif
#endif

#ifndef ARK_REALLOC
	#if ARKLIB_HAS_BUILTIN(__builtin_realloc)
		#define ARK_REALLOC __builtin_realloc
	#else
		#define ARK_REALLOC realloc
	#endif
#endif

#ifndef ARK_MEMSET
	#if ARKLIB_HAS_BUILTIN(__builtin_memset)
		#define ARK_MEMSET __builtin_memset
	#else
		#define ARK_MEMSET memset
	#endif
#endif

#ifndef ARK_MEMSET_INLINE
	#if ARKLIB_HAS_BUILTIN(__builtin_memset_inline)
		#define ARK_MEMSET_INLINE __builtin_memset_inline
	#else
		#define ARK_MEMSET_INLINE memset
	#endif
#endif

#ifndef ARK_MEMCPY
	#if ARKLIB_HAS_BUILTIN(__builtin_memcpy)
		#define ARK_MEMCPY __builtin_memcpy
	#else
		#define ARK_MEMCPY memcpy
	#endif
#endif

#ifndef ARK_MEMCPY_INLINE
	#if ARKLIB_HAS_BUILTIN(__builtin_memcpy_inline)
		#define ARK_MEMCPY_INLINE __builtin_memcpy_inline
	#else
		#define ARK_MEMCPY_INLINE memcpy
	#endif
#endif

#ifndef ARK_MEMMOVE
	#if ARKLIB_HAS_BUILTIN(__builtin_memmove)
		#define ARK_MEMMOVE __builtin_memmove
	#else
		#define ARK_MEMMOVE memmove
	#endif
#endif

#ifndef ARK_MEMCMP
	#if ARKLIB_HAS_BUILTIN(__builtin_memcmp)
		#define ARK_MEMCMP __builtin_memcmp
	#else
		#define ARK_MEMCMP memcmp
	#endif
#endif

#ifndef ARK_MEMCHR
	#if ARKLIB_HAS_BUILTIN(__builtin_memchr)
		#define ARK_MEMCHR __builtin_memchr
	#else
		#define ARK_MEMCHR memchr
	#endif
#endif

#ifndef ARK_STRLEN
	#if ARKLIB_HAS_BUILTIN(__builtin_strlen)
		#define ARK_STRLEN (__builtin_strlen)
	#else
		#define ARK_STRLEN strlen
	#endif
#endif

#ifndef ARK_STRCPY
	#if ARKLIB_HAS_BUILTIN(__builtin_strcpy)
		#define ARK_STRCPY __builtin_strcpy
	#else
		#define ARK_STRCPY strcpy
	#endif
#endif

#ifndef ARK_STRCMP
	#if ARKLIB_HAS_BUILTIN(__builtin_strcmp)
		#define ARK_STRCMP __builtin_strcmp
	#else
		#define ARK_STRCMP strcmp
	#endif
#endif

#ifndef ARK_STRNCMP
	#if ARKLIB_HAS_BUILTIN(__builtin_strncmp)
		#define ARK_STRNCMP __builtin_strncmp
	#else
		#define ARK_STRNCMP strncmp
	#endif
#endif

#ifndef ARK_STRCHR
	#if ARKLIB_HAS_BUILTIN(__builtin_strchr)
		#define ARK_STRCHR __builtin_strchr
	#else
		#define ARK_STRCHR strchr
	#endif
#endif

#ifndef ARK_STRRCHR
	#if ARKLIB_HAS_BUILTIN(__builtin_strrchr)
		#define ARK_STRRCHR __builtin_strrchr
	#else
		#define ARK_STRRCHR strrchr
	#endif
#endif

#define $line __LINE__

#define $file __FILE_NAME__

#define $file_path ARK_FILE

#define $fnsig __extension__ __PRETTY_FUNCTION__

#define $function ARK_FUNCTION

#define ark_relocate ARK_TRIVIALLY_RELOCATE

/* Pointer Qualifiers/Bound Annotations */
#undef __nonnull__
#define __nonnull__ _Nonnull

#undef __nullable__
#define __nullable__ _Nullable

#undef __noalias__
#define __noalias__ __restrict__ __nonnull__

#undef __obj_size__
#define __obj_size__(Type) __attr_pass_objsz__ (Type) const

#undef __dyn_obj_size__
#define __dyn_obj_size__(Type) __attr_pass_dyn_objsz__ (Type) const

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

#endif /* ARK_INTERNALS_CRT_H_ */
