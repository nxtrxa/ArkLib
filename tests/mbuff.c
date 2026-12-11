#import "arklib.h"

int main () {

	ark_monotonic_buffer (mbuff);
	ark_monotonic_buffer_scope (mbuff) {
		i32* arr = ark_monotonic_buffer_alloc (mbuff, 10, 4);
		(u0) ark_printfn ("used: {}", mbuff->curr - mbuff->begin);
	}
	(u0) ark_printn (mbuff->curr - mbuff->begin);

	return 0;
}
