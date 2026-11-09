#ifndef ARK_PAIR_H_
#define ARK_PAIR_H_

#include "internals/arkdefs.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	#define pair	  ark_pair
	#define make_pair ark_make_pair
#endif

#define ark_pair_t(...) ark_pp_concat (ark_pair_t_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_pair_t_1(T_) struct ark_pp_concat (T_, _pair)

#define ark_pair_t_2(T_, U_) struct ark_pp_concat (T_, _, U_, _pair)

#define ark_pair(...) ark_pp_concat (ark_pair_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_pair_1(T_)                                                                                                 \
	ark_pair_t (T_) {                                                                                                  \
		T_ first;                                                                                                      \
		T_ second;                                                                                                     \
	}

#define ark_pair_2(T_, U_)                                                                                             \
	ark_pair_t (T_, U_) {                                                                                              \
		T_ first;                                                                                                      \
		U_ second;                                                                                                     \
	}

#define ark_pair_3(T_, First_, Second_)                                                                                \
	ark_pair_t (T_) {                                                                                                  \
		T_ First_;                                                                                                     \
		T_ Second_;                                                                                                    \
	}

#define ark_pair_4(T_, U_, First_, Second_)                                                                            \
	ark_pair_t (T_, U_) {                                                                                              \
		T_ First_;                                                                                                     \
		U_ Second_;                                                                                                    \
	}

#define ark_make_pair(...) ark_pp_concat (ark_make_pair_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_make_pair_2(First_, Second_) {First_, Second_}

#define ark_make_pair_3(T_, First_, Second_)                                                                           \
	(ark_pair_t (T_)) {                                                                                                \
		First_, Second_                                                                                                \
	}

#define ark_make_pair_4(T_, U_, First_, Second_)                                                                       \
	(ark_pair_t (T_, U_)) {                                                                                            \
		First_, Second_                                                                                                \
	}

ARK_END

#endif // ARK_PAIR_H_
