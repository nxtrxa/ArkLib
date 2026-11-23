#ifndef ARK_UTILS_H_
#define ARK_UTILS_H_

#import "internals/arkdefs.h"

ARK_BEGIN

ARK_CLASS (ark_cargs) {
	char* argv;
	char* env;
	int	  argc;
};

__decl_overloadable__ __decl_static_inline__ ark_cargs ark_shift_cargs (int* argc, char*** argv, char*** env) {
	char* arg = nullptr;
	char* e	  = nullptr;
	if (*argc > 0) {
		arg = **argv;
		(*argv)++;
		(*argc)--;
	}
	if (*env) {
		e = (**env);
		(*env)++;
	}
	return (ark_cargs) {arg, e, *argc};
}

__decl_overloadable__ __decl_static_inline__ char* ark_shift_cargs (int* argc, char*** argv) {
	if (*argc > 0) {
		char* arg = **argv;
		(*argv)++;
		(*argc)--;
		return arg;
	}
	return nullptr;
}

__decl_const__ __decl_static_inline__ bool ark_buffers_overlap (U0* buff1_, sz len1_, U0* buff2_, sz len2_) {
	if (len1_ == 0 || len2_ == 0 || !buff1_ || !buff2_) return false;

	uintptr_t base1 = (uintptr_t)buff1_;
	uintptr_t base2 = (uintptr_t)buff2_;

	if (base1 < base2) {
		return (base2 - base1) < len1_;
	} else {
		return (base1 - base2) < len2_;
	}
}


ARK_END

#endif /* ARK_UTILS_H_ */
