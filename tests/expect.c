#define ARK_NAMESPACE
// #import "arklib.h"

#import "arkexpect.h"
#import "stdckdint.h"

ARK_BEGIN

#define ARK_EXPECT_CONTEXT MAIN

faultdefs (ZERO, OVERFLOW);

expect (sz) mul_if_pos (sz x, sz y) {
	if (!y) return unexpected (ZERO);

	sz r;
	if (ckd_mul (&r, x, y)) return unexpected (OVERFLOW);
	return expected (r);
}

int main () { }
