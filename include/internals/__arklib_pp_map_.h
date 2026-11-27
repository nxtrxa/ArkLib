#ifndef ARKLIB_INTERNALS_PP_MAP_H_
#define ARKLIB_INTERNALS_PP_MAP_H_

#define __ark_pp_parens_ ()

#define __ark_pp_eval_(...)	 __ark_pp_eval_3 (__ark_pp_eval_3 (__ark_pp_eval_3 (__ark_pp_eval_3 (__VA_ARGS__))))
#define __ark_pp_eval_3(...) __ark_pp_eval_2 (__ark_pp_eval_2 (__ark_pp_eval_2 (__ark_pp_eval_2 (__VA_ARGS__))))
#define __ark_pp_eval_2(...) __ark_pp_eval_1 (__ark_pp_eval_1 (__ark_pp_eval_1 (__ark_pp_eval_1 (__VA_ARGS__))))
#define __ark_pp_eval_1(...) __VA_ARGS__

#define __ark_pp_map_step_(F, A, ...) F (A) __VA_OPT__ (, __ark_pp_remap_ __ark_pp_parens_ (F, __VA_ARGS__))
#define __ark_pp_remap_()			  __ark_pp_map_step_


#endif /* ARKLIB_INTERNALS_PP_MAP_H_ */
