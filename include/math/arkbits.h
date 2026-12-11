#ifndef ARKLIB_MATH_BITS_H_
#define ARKLIB_MATH_BITS_H_

#import "__stddef_max_align_t.h"
#import "arkdefs.h"

#ifdef ARK_NAMESPACE
	#define MATH_MAX_ALIGN		 ARK_MATH_MAX_ALIGN
	#define math_min			 ark_math_min
	#define math_max			 ark_math_max
	#define math_is_pow2		 ark_math_is_pow2
	#define math_align_up_pow2	 ark_math_align_up_pow2
	#define math_align_down_pow2 ark_math_align_down_pow2
	#define math_align_up		 ark_math_align_up
	#define math_align_down		 ark_math_align_down
	#define math_mod			 ark_math_mod
#elif defined(ARK_MATH_NAMESPACE)
	#define MAX_ALIGN		ARK_MATH_MAX_ALIGN
	#define min				ark_math_min
	#define max				ark_math_max
	#define is_pow2			ark_math_is_pow2
	#define align_up_pow2	ark_math_align_up_pow2
	#define align_down_pow2 ark_math_align_down_pow2
	#define align_up		ark_math_align_up
	#define align_down		ark_math_align_down
	#define mod				ark_math_mod
#endif

static constexpr sz ARK_MATH_MAX_ALIGN = alignof (max_align_t);

/* Min / Max Macros */

#define ark_math_min(...) ark_pp_concat (__ark_math_min_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)
#define ark_math_max(...) ark_pp_concat (__ark_math_max_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define __ark_math_min_2(X, Y)                                                                                         \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		(__x_ < __y_) ? __x_ : __y_;                                                                                   \
	})

#define __ark_math_min_3(X, Y, Z)                                                                                      \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		auto __z_ = (Z);                                                                                               \
		__y_	  = (__x_ < __y_) ? __x_ : __y_;                                                                       \
		(__y_ < __z_) ? __y_ : __z_;                                                                                   \
	})

#define __ark_math_min_4(X, Y, Z, W)                                                                                   \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		auto __z_ = (Z);                                                                                               \
		auto __w_ = (W);                                                                                               \
		__x_	  = (__x_ < __y_) ? __x_ : __y_;                                                                       \
		__x_	  = (__x_ < __z_) ? __x_ : __z_;                                                                       \
		(__x_ < __w_) ? __x_ : __w_;                                                                                   \
	})

#define __ark_math_max_2(X, Y)                                                                                         \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		(__x_ > __y_) ? __x_ : __y_;                                                                                   \
	})

#define __ark_math_max_3(X, Y, Z)                                                                                      \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		auto __z_ = (Z);                                                                                               \
		__x_	  = (__x_ > __y_) ? __x_ : __y_;                                                                       \
		(__x_ > __z_) ? __x_ : __z_;                                                                                   \
	})

#define __ark_math_max_4(X, Y, Z, W)                                                                                   \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		auto __y_ = (Y);                                                                                               \
		auto __z_ = (Z);                                                                                               \
		auto __w_ = (W);                                                                                               \
		__x_	  = (__x_ > __y_) ? __x_ : __y_;                                                                       \
		__x_	  = (__x_ > __z_) ? __x_ : __z_;                                                                       \
		(__x_ > __w_) ? __x_ : __w_;                                                                                   \
	})

/* Alignment and Power of Two Math */
#define ark_math_is_pow2(X_) !(((X_) & (X_ - 1)))

#define ark_math_align_up_pow2(X_) (((u64)(X_) <= 1) ? 1 : (1UL << (64 - ARK_CLZLL ((u64)(X_) - 1))))

#define ark_math_align_down_pow2(X_) (((u64)(X_) == 0) ? 0 : (1UL << (64 - ARK_CLZLL ((u64)(X_)) - 1)))

#define ark_math_align_up(N_, Align_) (((N_) + ((Align_) - 1)) & ~((Align_) - 1))

#define ark_math_align_down(N_, Align_) ((N_) & ~((Align_) - 1))

#define ark_math_mod(...) ark_pp_concat (ark_math_mod_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_math_mod_1(X)                                                                                              \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		(__x_ > 0) ? (__x_) : (-(__x_));                                                                               \
	})

#define ark_math_mod_2(Type, X)                                                                                        \
	({                                                                                                                 \
		auto __x_ = (X);                                                                                               \
		(__x_ > 0) ? (Type)(__x_) : (Type)(-(__x_));                                                                   \
	})

#endif /* ARKLIB_MATH_BITS_H_ */
