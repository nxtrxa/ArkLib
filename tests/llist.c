#include "collections/arkllist.h"
#define ARK_NAMESPACE
#import "arklib.h"

ARK_BEGIN

typedef struct {
	i32 i;
	f32 f;
} data_t;

#define data_t(I_, F_)                                                                                                 \
	(data_t) {                                                                                                         \
		.i = I_, .f = F_                                                                                               \
	}

int main () {
	ark_raii (ark_sync_arena)* main_arena = ark_make_sync_arena (KiB (1), ARK_SYNC_ARENA_DEFAULT).unwrap;
	ark_monotonic_buffer (mbuff);
	ark_llist (data_t) ll = ark_make_llist (data_t, ark_monotonic_buffer_allocator (mbuff));

	data_t d = {.i = 0, .f = 1.4};

	// ark_llist_push_back (ll, d);
	// ark_llist_push_back (ll, {.i = 1, .f = 1.4});
	// ark_llist_push_back (ll, {.i = 2, .f = 1.4});
	// ark_llist_push_back (ll, {.i = 3, .f = 1.4});
	// ark_llist_push_back (ll, {.i = 4, .f = 1.4});
	// ark_llist_push_front (ll, {.i = 5, .f = 1.4});
	// ark_llist_push_front (ll, {.i = 6, .f = 1.4});
	// ark_llist_push_front (ll, {.i = 7, .f = 1.4});

	if (ark_llist_insert (ll, 0, {.i = 14, .f = 7.4})) {
		printf ("%d %f\n", ark_llist_get_node (ll, 4)->_data.i, ark_llist_get_node (ll, 4)->_data.f);
	}

	printf ("%zu\n", ll._len);

	$ll_foreach (item, ll) {
		printf ("%d %f\n", item->i, item->f);
	}

	ark_destroy_llist (ll);

	// data_t d;
	// d = (data_t) {1, 2.0};
	// ark_llist_push_back (ll, data_t, d);
	// ark_llist_push_back (ll, data_t, data_t (1, 4.7));
	// ark_llist_push_back (ll, data_t, data_t (1, 4.7));
	// ark_llist_push_front (ll, data_t, data_t (1, 4.7));
	//
	// ark_llist_delete (ll, 2);
	//
	// printf ("node len: %zu\n", (size_t)ll->len);
	// $for (i, ll->len)
	// 	printf ("[%i] : { %i, %f }\n", (int)i, ark_llist_get (ll, i).i, ark_llist_get (ll, i).f);

	return 0;
}
