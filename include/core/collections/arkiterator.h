#ifndef ARK_INTERFACES_ITERATOR_H_
#define ARK_INTERFACES_ITERATOR_H_

#import "internals/arkdefs.h"

ARK_BEGIN

#ifdef ARK_NAMESPACE
	#define iterator	   ark_iterator
	#define make_iterator  ark_make_iterator
	#define iterate		   ark_iterate
	#define iterator_next  ark_iterator_next
	#define iterator_all   ark_iterator_all
	#define iterator_any   ark_iterator_any
	#define iterator_chain ark_iterator_chain
	#define iterator_zip   ark_iterator_zip
	#define iterator_cycle ark_iterator_cycle
#endif

#define ark_iterator_t(Typename) struct ark_pp_concat (Typename, _iterator)

#define ark_iterator(Typename)                                                                                         \
	ark_iterator_t (Typename) {                                                                                        \
		Typename* __nonnull__ _begin;                                                                                  \
		Typename* __nonnull__ _end;                                                                                    \
		Typename* __nonnull__ _current;                                                                                \
	}

#define ark_class_iterator(Typename, Name, ...) ark_iterator (Typename) Name = ark_make_iterator (Typename, __VA_ARGS__)

#define ark_make_iterator(...) ark_pp_concat (__ark_make_iterator_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define __ark_make_iterator_2(Typename, CArray)                                                                        \
	({                                                                                                                 \
		$static_assert ($typematch (Typename, (*(CArray))));                                                           \
		auto ___begin__						= (CArray);                                                                \
		auto ___end__						= ((CArray) + countof (CArray));                                           \
		ark_iterator (Typename) __iterator_ = {                                                                        \
			._begin	  = ___begin__,                                                                                    \
			._end	  = ___end__,                                                                                      \
			._current = ___begin__,                                                                                    \
		};                                                                                                             \
		__iterator_;                                                                                                   \
	})

#define __ark_make_iterator_3(Typename, Begin, End)                                                                    \
	({                                                                                                                 \
		$static_assert ($typematch (Typename, (*(Begin))));                                                            \
		(ark_iterator (Typename)) {                                                                                    \
			._begin	  = Begin,                                                                                         \
			._end	  = End,                                                                                           \
			._current = Begin,                                                                                         \
		};                                                                                                             \
	})

#define ark_iterator_finished(It) ((It)._current == (It)._end)

#define ark_iterate(X, It) for (auto(X) = (It)._begin; X != (It)._end; ++(X))

#define ark_iterator_next(It)                                                                                          \
	({                                                                                                                 \
		((It)._current < (It)._end) ? ++(It)._current : ({                                                             \
			(It)._current = (It)._begin;                                                                               \
			(It)._begin;                                                                                               \
		});                                                                                                            \
	})


#define ark_iterator_all(It, X, Condition)                                                                             \
	({                                                                                                                 \
		bool __result_ = true;                                                                                         \
		ark_iterate ((X), (It)) {                                                                                      \
			if (!(Condition)) __result_ = false;                                                                       \
		}                                                                                                              \
		__result_;                                                                                                     \
	})

#define ark_iterator_any(It, X, Condition)                                                                             \
	({                                                                                                                 \
		bool __result_ = false;                                                                                        \
		ark_iterate ((X), (It)) {                                                                                      \
			if (Condition) __result_ = true;                                                                           \
		}                                                                                                              \
		__result_;                                                                                                     \
	})

/*
 * Cycle through N times.
 */
#define ark_iterator_cycle(X, It, N_)                                                                                  \
	typeof_unqual (N_) ark_iterator_counter_##X##_##N_ = 0;                                                            \
	for (auto(X) = (It)._begin; ark_iterator_counter_##X##_##N_ < (N_);                                                \
		 (X)	 = ark_iterator_next (It), ++ark_iterator_counter_##X##_##N_)


#define ark_iterator_chain(...) ark_pp_concat (ark_iterator_chain_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_iterator_chain_3(X, It1, It2)                                                                              \
	$static_assert ($typematch ((It1), (It2)), "iterators must have the same type");                                   \
	for (int __chain_state_##X = 0; __chain_state_##X < 2; ++__chain_state_##X)                                        \
		for (auto X		   = (__chain_state_##X == 0) ? (It1)._begin : (It2)._begin,                                   \
				  _end_##X = (__chain_state_##X == 0) ? (It1)._end : (It2)._end;                                       \
			 X != _end_##X;                                                                                            \
			 ++X)

#define ark_iterator_chain_4(X, It1, It2, It3)                                                                         \
	$static_assert ($typematch ((It1), (It2)) && $typematch ((It2), (It3)), "iterators must have the same type");      \
	for (int __chain_state_##X = 0; __chain_state_##X < 3; ++__chain_state_##X)                                        \
		for (auto X		   = (__chain_state_##X == 0)	? (It1)._begin                                                 \
							 : (__chain_state_##X == 1) ? (It2)._begin                                                 \
														: (It3)._begin,                                                \
				  _end_##X = (__chain_state_##X == 0)	? (It1)._end                                                   \
							 : (__chain_state_##X == 1) ? (It2)._end                                                   \
														: (It3)._end;                                                  \
			 X != _end_##X;                                                                                            \
			 ++X)

#define ark_iterator_chain_5(X, It1, It2, It3, It4)                                                                    \
	$static_assert (                                                                                                   \
		$typematch ((It1), (It2)) && $typematch ((It2), (It3)) && $typematch ((It3), (It4)),                           \
		"Iterators type do not match"                                                                                  \
	);                                                                                                                 \
	for (int __chain_state_##X = 0; __chain_state_##X < 4; ++__chain_state_##X)                                        \
		for (auto X		   = (__chain_state_##X == 0)	? (It1)._begin                                                 \
							 : (__chain_state_##X == 1) ? (It2)._begin                                                 \
							 : (__chain_state_##X == 2) ? (It3)._begin                                                 \
														: (It4)._begin,                                                \
				  _end_##X = (__chain_state_##X == 0)	? (It1)._end                                                   \
							 : (__chain_state_##X == 1) ? (It2)._end                                                   \
							 : (__chain_state_##X == 2) ? (It3)._end                                                   \
														: (It4)._end;                                                  \
			 X != _end_##X;                                                                                            \
			 ++X)

#define ark_iterator_zip(...) ark_pp_concat (ark_iterator_zip_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_iterator_zip_3(X, It1, It2)                                                                                \
	for (                                                                                                              \
		struct {                                                                                                       \
			typeof ((It1)._begin) it1;                                                                                 \
			typeof ((It2)._begin) it2;                                                                                 \
		}(X) = (typeof (X)) {.it1 = (It1)._begin, .it2 = (It2)._begin};                                                \
		(X).it1 != (It1)._end && (X).it2 != (It2)._end;                                                                \
		++(X).it1, ++(X).it2)

#define ark_iterator_zip_4(X, It1, It2, It3)                                                                           \
	for (                                                                                                              \
		struct {                                                                                                       \
			typeof ((It1)._begin) it1;                                                                                 \
			typeof ((It2)._begin) it2;                                                                                 \
			typeof ((It3)._begin) it3;                                                                                 \
		}(X) = (typeof (X)) {.it1 = (It1)._begin, .it2 = (It2)._begin, .it3 = (It3)._begin};                           \
		(X).it1 != (It1)._end && (X).it2 != (It2)._end && (X).it3 != (It3)._end;                                       \
		++(X).it1, ++(X).it2, ++(X).it3)

#define ark_iterator_zip_5(X, It1, It2, It3, It4)                                                                      \
	for (                                                                                                              \
		struct {                                                                                                       \
			typeof ((It1)._begin) it1;                                                                                 \
			typeof ((It2)._begin) it2;                                                                                 \
			typeof ((It3)._begin) it3;                                                                                 \
			typeof ((It4)._begin) it4;                                                                                 \
		}(X) = (typeof (X)) {.it1 = (It1)._begin, .it2 = (It2)._begin, .it3 = (It3)._begin, .it4 = (It4)._begin};      \
		(X).it1 != (It1)._end && (X).it2 != (It2)._end && (X).it3 != (It3)._end && (X).it4 != (It4)._end;              \
		++(X).it1, ++(X).it2, ++(X).it3, ++(X).it4)

ARK_END

#endif /* ARK_INTERFACES_ITERATOR_H_ */
