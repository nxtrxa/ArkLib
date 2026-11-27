/*
 * Copyright (c) 2026 Murilo Gonzalez. All Rights Reserved.
 *
 *              ARKLIB INTERNALS MACRO MANIP
 *
 *  Helper macros to concatenation, argument count and macro overloading
 *
 */
#ifndef ARKLIB_INTERNALS_PPMANIP_H_
#define ARKLIB_INTERNALS_PPMANIP_H_

#import "__arklib_pp_arg_foreach_.h"
#import "__arklib_pp_concat_.h"
#import "__arklib_pp_foreach.h"
#import "__arklib_pp_if_else_.h"
#import "__arklib_pp_map_.h"
#import "__arklib_pp_nargs_.h"
#import "__arklib_pp_stringfy_.h"
#import "__arklib_pp_unique_id_.h"
#import "__arklib_pp_va_arg_n_.h"

#define ark_pp_stringfy(...) __ARKLIB_STRINGFY_ (__VA_ARGS__)

#define ark_pp_concat(...) __ARKLIB_CONCAT_ (__ARKLIB_CONCAT_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_pp_unwrap(...) __VA_ARGS__

#define ark_pp_nargs(...) __NARGS_ (__VA_ARGS__ __VA_OPT__ (, ) __RSEQ_N_ ())

#define ark_pp_if_else(Cond, Then, Else) ark_pp_concat (__IF_ELSE_, Cond) (Then, Else)
#define ark_pp_if(Cond, ...)			 ark_pp_concat (__IF_, Cond) (__VA_ARGS__)

#define ark_pp_foreach(Macro, ...) ark_pp_concat (__ARKLIB_PP_FOREACH_, ark_pp_nargs (__VA_ARGS__)) (Macro, __VA_ARGS__)

#define ark_pp_arg_foreach(Macro, Arg, ...)                                                                            \
	ark_pp_concat (__ARKLIB_PP_ARG_FOREACH_, ark_pp_nargs (__VA_ARGS__)) (Macro, Arg, __VA_ARGS__)

#define ark_pp_unique_id(Base) __ARKLIB_UNIQUE_ID_ (Base, __COUNTER__)

#define ark_pp_va_argn(Nth) ark_pp_concat (ark_pp_va_arg_, Nth)

#define ark_pp_map(Macro, ...) __VA_OPT__ (__ark_pp_eval_ (__ark_pp_map_step_ (Macro, __VA_ARGS__)))

#endif /* ARKLIB_INTERNALS_PPMANIP_H_ */
