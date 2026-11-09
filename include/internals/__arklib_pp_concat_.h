#ifndef ARKLIB_INTERNALS_PP_CONCAT_H_
#define ARKLIB_INTERNALS_PP_CONCAT_H_

#define __ARKLIB_CONCAT_(a, b)	 ___ARKLIB_CONCAT__ (a, b)
#define ___ARKLIB_CONCAT__(a, b) a##b

#define __ARKLIB_CONCAT_2(a, b) __ARKLIB_CONCAT_2_ (a, b)

#define __ARKLIB_CONCAT_3(a, b, c) __ARKLIB_CONCAT_3_ (a, b, c)

#define __ARKLIB_CONCAT_4(a, b, c, d) __ARKLIB_CONCAT_4_ (a, b, c, d)

#define __ARKLIB_CONCAT_5(a, b, c, d, e) __ARKLIB_CONCAT_5_ (a, b, c, d, e)

#define __ARKLIB_CONCAT_2_(a, b) a##b

#define __ARKLIB_CONCAT_3_(a, b, c) a##b##c

#define __ARKLIB_CONCAT_4_(a, b, c, d) a##b##c##d

#define __ARKLIB_CONCAT_5_(a, b, c, d, e) a##b##c##d##e

#endif /* ARKLIB_INTERNALS_PP_CONCAT_H_ */
