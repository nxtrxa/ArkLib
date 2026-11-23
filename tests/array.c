#define ARK_NAMESPACE
#define IMPORT_ARKLIB
#import "arklib.h"

ARK_BEGIN

int int_compar_fn (int* a, int* b) {
	return *a - *b;
}

ARK_CLASS (S) {
	int a;
	int b;
};

int main (int argc, char** argv) {
	ark_array (i32, 12) arr = ark_make_array (i32, 12);
	ark_array_fill (arr, 1);

	$foreach (e $in_array (arr)) {
		printf ("%d ", *e);
	}
	putchar ('\n');
}
