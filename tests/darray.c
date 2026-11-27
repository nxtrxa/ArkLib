#import <stddefer.h>

#import "arklib.h"

ARK_BEGIN

#define defer _Defer

int main () {
	ark_darray (ark_string_view) svs = ark_make_darray (ark_string_view).unwrap;
	ark_darray (i32) ints			 = ark_make_darray (i32).unwrap;

	defer {
		ark_dump_struct (svs);
		ark_dump_struct (ints);
		ark_destroy_darray (svs);
		ark_destroy_darray (ints);
	}

	$catch_fault (ark_darray_static_push_back (svs, ark_make_string_view ("0 - S T R I N G")), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (svs, ark_make_string_view ("1 - S T R I N G")), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (svs, ark_make_string_view ("2 - S T R I N G")), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (svs, ark_make_string_view ("3 - S T R I N G")), f) {
		printf ("%s\n", f->_to_str);
	}

	$catch_fault (ark_darray_static_push_back (svs, ark_make_string_view ("4 - S T R I N G")), f) {
		printf ("%s\n", f->_to_str);
	}


	$catch_fault (ark_darray_static_push_back (ints, 0), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (ints, 1), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (ints, 2), f) {
		printf ("%s\n", f->_to_str);
	}
	$catch_fault (ark_darray_static_push_back (ints, 3), f) {
		printf ("%s\n", f->_to_str);
	}

	$catch_fault (ark_darray_static_push_back (ints, 4), f) {
		printf ("%s\n", f->_to_str);
	}

	ark_iterator (ark_string_view) svs_it = ark_darray_iterator (ark_string_view, svs);
	ark_iterator (i32) ints_it			  = ark_darray_iterator (i32, ints);

	ark_iterator_zip (x, svs_it, ints_it) {
		ark_printn (x.it1->_data, *x.it2);
	}

	// ark_iterate (x, ints_it) {
	// 	ark_printn (*x);
	// }

	return 0;
}
