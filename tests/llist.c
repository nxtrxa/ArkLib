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

	ark_llist_push_back (ll, d);
	ark_llist_push_back (ll, {.i = 1, .f = 1.4});
	ark_llist_push_back (ll, {.i = 2, .f = 1.4});
	ark_llist_push_back (ll, {.i = 3, .f = 1.4});
	ark_llist_push_back (ll, {.i = 4, .f = 1.4});

	ark_llist_push_front (ll, {.i = 5, .f = 1.4});
	ark_llist_push_front (ll, {.i = 6, .f = 1.4});
	ark_llist_push_front (ll, {.i = 7, .f = 1.4});

	ark_llist_insert (ll, 3, {.i = 0, .f = 0.0});
	ark_llist_insert (ll, 7, {.i = 4, .f = 7.4});
	ark_llist_insert (ll, 0, {.i = 7, .f = 7.4});
	ark_llist_insert (ll, 4, {.i = 9, .f = 7.4});

	printf ("%zu\n", ll._len);

	$llforeach (i, p, ll) {
		printf ("[%zu] : { %d, %f }\n", i, p->i, p->f);
	}

	ark_destroy_llist (ll);

	return 0;
}
