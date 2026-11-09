#define ARK_NAMESPACE
// #import "arklib.h"
// #import "stdbit.h"
// #import "stdckdint.h"
// #import "interfaces/arkexpect_interface.h"

#import "arkdefs.h"

ARK_BEGIN

ark_faultdefs (PROC_NULLPTR);

ark_expect (proc, f64) proc (f64 matrix_[static 4][4]) {
	if (!matrix_) return ark_unexpected (proc, PROC_NULLPTR, "MATRIX is null");
	return ark_expected (proc, matrix_[0][0]);
}

fault print (u0) {
	f64 m[4][4] = {};

	f64 r = ark_propagate_unexpected (proc (m));
	printf ("%f\n", r);
	return ARK_SUCCESS;
}

ark_expect (proc_2, f64) proc_2 () {
	ark_propagate_fault (proc_2, print ());
	f64 m[4][4] = {};
	f64 r		= ark_propagate_unexpected (proc_2, proc (m));
	return ark_expected (proc_2, r);
}

int main () {
	fault f = print ();
	$catch_fault (f, e) {
		printf ("%s\n", e->_to_str);
	}
}
