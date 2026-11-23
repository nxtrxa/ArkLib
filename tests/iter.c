#define ARK_NAMESPACE
#import "arklib.h"

ARK_BEGIN

#define $from(Obj)                                                                                                     \
	(Obj)->__ark_class_iterable_member_, (Obj)->__ark_class_iterable_member_ + (Obj)->__ark_class_lenght_member_

int main (u0) {
	ark_array (i32, 4) arr		   = ark_make_array (i32, 4);
	ark_raii (ark_darray) (i32) da = ark_make_darray (i32, 4).unwrap;
	i32				carr[4]		   = {1, 2, 3, 4};
	i32				carr2[4]	   = {5, 6, 7, 8};
	ark_string_view sv			   = ark_make_string_view ("String");

	ark_iterator (i32) arr_iter	  = ark_make_iterator (i32, $from_array (arr));
	ark_iterator (i32) carr_iter  = ark_make_iterator (i32, carr);
	ark_iterator (i32) carr2_iter = ark_make_iterator (i32, carr2);
	ark_iterator (Char) sv_iter	  = ark_make_iterator (Char, $from_string (sv));

	ark_iterate (x, carr_iter) {
		printf ("%i\n", (int)*x);
	}

	if (ark_iterator_all (carr_iter, x, *x > 0)) {
		printf ("all are positive\n");
	}

	if (ark_iterator_any (carr2_iter, x, *x < 0)) {
		printf ("at least one is negative\n");
	}

	$foreach (i, e $in_array (arr)) {
		*e = i * i;
	}

	ark_iterator_chain (x, carr_iter, carr2_iter, arr_iter) {
		printf ("%i ,", *x);
	}

	ark_iterator_zip (x, carr_iter, carr2_iter, sv_iter) {
		printf ("%i - %i - %c \n", *x.it1, *x.it2, *x.it3);
	}

	ark_iterator_cycle (x, sv_iter, 20) {
		printf ("%c ", *x);
	}
}
