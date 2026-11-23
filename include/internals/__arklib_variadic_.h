#ifndef ARKLIB_INTERNALS_VARIADIC_H_
#define ARKLIB_INTERNALS_VARIADIC_H_

/**
 *  @name  ark_variadic
 *  @kind  function-macro
 *  @brief declares an array of type TYPENAME and size COUNT.
 *
 *  @param TYPENAME : type of the variadic arguments
 *  @param COUNT    :
 *
 **/
#define ark_variadic(...) ark_pp_concat (__ark_variadic_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_variadic_args(Typename, ...)                                                                               \
	countof ((Typename[]) {__VA_ARGS__}), (Typename[]) {                                                               \
		__VA_ARGS__                                                                                                    \
	}

#define __ark_variadic_2(Typename, Count) const Typename[static (Count)]

#define __ark_variadic_3(Typename, Count, Arg) const Typename Arg[static (Count)]

#endif /* ARKLIB_INTERNALS_VARIADIC_H_ */
