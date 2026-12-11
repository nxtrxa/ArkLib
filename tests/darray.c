#import <stddefer.h>

#import "arklib.h"

ARK_BEGIN

#define defer _Defer

int main () {
	// ark_class_sync_arena_unwrap (main_arena);
	ark_monotonic_buffer (mbuff);
	ark_class_darray_unwrap (i32, da, ark_monotonic_buffer_allocator (mbuff), 0);

	ark_darray_vpush_back (da, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10);

	$foreach (e $in_darray (da)) {
		$catch (ark_printf ("{} ", *e), f, ark_dump_fault (f));
	}

	putchar ('\n');
	i32 a = ark_darray_get (da, 10).unwrap;

	(u0) ark_printn (a);

	putchar ('\n');

	ark_slice (i32) sl = ark_darray_slice (i32, da);

	$foreach (e $in_slice (sl)) {
		$catch (ark_printf ("{} ", *e), f, ark_dump_fault (f));
	}

	putchar ('\n');

	ark_monotonic_buffer_scope (mbuff) {
		i32* arr = ark_monotonic_buffer_alloc (mbuff, 10, 4);
	}

	return 0;
}
