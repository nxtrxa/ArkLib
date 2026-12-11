#import "arklib.h"

ARK_BEGIN

int main (int argc, char** argv) {
	ark_unused (argc, argv);

	int	 arr[8]					   = {1, 2, 3, 4, 5, 6, 7, 8};
	int* ptr					   = arr;
	ark_raii (ark_darray) (i32) da = ark_make_darray (i32).unwrap;
	ark_darray_vpush_back (da, 14, 17, 47, 74);

	ark_slice (i32) sl	= ark_make_slice (i32, arr, 8);
	ark_slice (i32) sl2 = ark_make_slice (i32, ptr, 4);
	ark_slice (i32) sl3 = ark_darray_slice (i32, da);

	$foreach (e $in_slice (sl)) {
		(u0) ark_printf ("{} ", *e);
	}
	putchar ('\n');
	$foreach (e $in_slice (sl2)) {
		(u0) ark_printf ("{} ", *e);
	}
	putchar ('\n');
	$foreach (e $in_slice (sl3)) {
		(u0) ark_printf ("{} ", *e);
	}

	ark_slice_windows (w, 3, sl) {
		(u0) ark_printn (w[0], w[1], w[2]);
	}

	ark_slice_windows (w, 4, arr, countof (arr)) {
		(u0) ark_printn (w[0], w[1], w[2], w[3]);
	}

	ark_slice_vwindows (w, 4, (1, 2, 3, 4, 5, 6)) {
		(u0) ark_printn (w[0], w[1], w[2], w[3]);
	}


	return 0;
}
