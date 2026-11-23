#ifndef ARK_COLLECTIONS_LLIST_H_
#define ARK_COLLECTIONS_LLIST_H_

#import "interfaces/arkallocator_interface.h"

ARK_BEGIN

#define ark_llist_t(Type) struct ark_pp_concat (Type, _llist)

#define ark_node_t(Type) struct ark_pp_concat (Type, _node)

#define ark_llist_node_def(Type)                                                                                       \
	ark_node_t (Type) {                                                                                                \
		ark_class_next_member (ark_node_t (Type)*, _next);                                                             \
		ark_class_prev_member (ark_node_t (Type)*, _prev);                                                             \
		ark_class_payload_member (Type, _payload);                                                                     \
	}

#define ark_llist_def(Type)                                                                                            \
	ark_llist_t (Type) {                                                                                               \
		ark_class_head_member (ark_node_t (Type)*, _head);                                                             \
		ark_class_tail_member (ark_node_t (Type)*, _tail);                                                             \
		sz			  _len;                                                                                            \
		ark_allocator _allocator;                                                                                      \
	}

#define ark_llist(Type)                                                                                                \
	ark_llist_node_def (Type);                                                                                         \
	ark_llist_def (Type)

typedef ark_llist_node_def (u0_p) ark_llist_node;
typedef ark_llist_def (u0_p) ark_llist;

#define ark_llist_node_t(LList)	   typeof (*(LList)->_head)
#define ark_llist_data_t(LList)	   typeof ((LList)->_head->_payload)
#define ark_llist_sizeof(LList)	   sizeof (*(LList)->_head)
#define ark_llist_alignof(LList)   alignof (*(LList)->_head)
#define ark_llist_data_szof(LList) sizeof (*(LList)->_head->_payload)
#define ark_llist_data_alof(LList) alignof (*(LList)->_head->_payload)

#define ark_make_llist(...) ark_pp_concat (ark_make_llist_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_make_llist_1(Type)                                                                                         \
	({                                                                                                                 \
		(ark_llist_t (Type)) {                                                                                         \
			._allocator = arkstd_allocator (),                                                                         \
		};                                                                                                             \
	})

#define ark_make_llist_2(Type, Allocator)                                                                              \
	({                                                                                                                 \
		(ark_llist_t (Type)) {                                                                                         \
			._allocator = (Allocator),                                                                                 \
		};                                                                                                             \
	})

#define ark_destroy_llist(...) ark_pp_concat (ark_destroy_llist_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_destroy_llist_1(LList)                                                                                     \
	do {                                                                                                               \
		if ((LList)._allocator._vptr->_dealloc) {                                                                      \
			$llfor (__node_, (LList)._head) {                                                                          \
				ark_report_deallocation ((u0*)__node_);                                                                \
				(LList)._allocator._vptr->_dealloc ((LList)._allocator._ctx, (u0*)__node_);                            \
			}                                                                                                          \
		}                                                                                                              \
	} while (0)

#define ark_destroy_llist_2(LList, NodeDestructor)                                                                     \
	do {                                                                                                               \
		if ((LList)._allocator._vptr->_dealloc) {                                                                      \
			$llfor (__node_, (LList)._head) {                                                                          \
				ark_report_deallocation ((u0*)__node_);                                                                \
				NodeDestructor (__node_);                                                                              \
				(LList)._allocator._vptr->_dealloc ((LList)._allocator._ctx, (u0*)__node_);                            \
			}                                                                                                          \
		}                                                                                                              \
	} while (0)


#define ark_llist_push_back(LList, ...)                                                                                \
	__ark_llist_push_back_ (                                                                                           \
		ark_pp_unique_id (__llist_), ark_pp_unique_id (__success_), ark_pp_unique_id (__node_), (LList), __VA_ARGS__   \
	)

#define __ark_llist_push_back_(LL, S, N, LList, ...)                                                                   \
	ARKLIB_PRAGMA_PUSH                                                                                                 \
	ARKLIB_PRAGMA_IGNORE ("-Wpedantic")                                                                                \
	({                                                                                                                 \
		auto LL					 = &LList;                                                                             \
		bool S					 = false;                                                                              \
		ark_llist_node_t (LL)* N = ark_allocator_talloc (LL->_allocator, N);                                           \
		$likely (N) {                                                                                                  \
			*N = (typeof (*N)) {                                                                                       \
				._prev	  = LL->_tail,                                                                                 \
				._payload = (ark_llist_data_t (LL))__VA_ARGS__,                                                        \
			};                                                                                                         \
			$likely (N->_prev) {                                                                                       \
				LL->_tail		= N;                                                                                   \
				N->_prev->_next = LL->_tail;                                                                           \
			} else {                                                                                                   \
				LL->_head = N;                                                                                         \
				LL->_tail = N;                                                                                         \
			}                                                                                                          \
			LL->_len++;                                                                                                \
			S = true;                                                                                                  \
		}                                                                                                              \
		S;                                                                                                             \
	}) ARKLIB_PRAGMA_POP

#define ark_llist_push_front(LList, ...)                                                                               \
	__ark_llist_push_front_ (                                                                                          \
		ark_pp_unique_id (__llist_), ark_pp_unique_id (__success_), ark_pp_unique_id (__node_), (LList), __VA_ARGS__   \
	)

#define __ark_llist_push_front_(LL, S, N, LList, ...)                                                                  \
	ARKLIB_PRAGMA_PUSH                                                                                                 \
	ARKLIB_PRAGMA_IGNORE ("-Wpedantic")                                                                                \
	({                                                                                                                 \
		auto LL					 = &LList;                                                                             \
		bool S					 = false;                                                                              \
		ark_llist_node_t (LL)* N = ark_allocator_talloc (LL->_allocator, N);                                           \
		$likely (N) {                                                                                                  \
			*N = (typeof (*N)) {                                                                                       \
				._next	  = LL->_head,                                                                                 \
				._payload = (ark_llist_data_t (LL))__VA_ARGS__,                                                        \
			};                                                                                                         \
			$likely (N->_next) {                                                                                       \
				LL->_head = N;                                                                                         \
			} else {                                                                                                   \
				LL->_head = N;                                                                                         \
				LL->_tail = N;                                                                                         \
			}                                                                                                          \
			LL->_len++;                                                                                                \
			S = true;                                                                                                  \
		}                                                                                                              \
		S;                                                                                                             \
	}) ARKLIB_PRAGMA_POP

#define ark_llist_insert(LList, Pos, ...)                                                                              \
	__ark_llist_insert_ (                                                                                              \
		ark_pp_unique_id (__llist_),                                                                                   \
		ark_pp_unique_id (__success_),                                                                                 \
		ark_pp_unique_id (__node_),                                                                                    \
		ark_pp_unique_id (__index_),                                                                                   \
		(LList),                                                                                                       \
		(Pos),                                                                                                         \
		__VA_ARGS__                                                                                                    \
	)

#define __ark_llist_insert_(LL, S, N, P, LList, Pos, ...)                                                              \
	ARKLIB_PRAGMA_PUSH                                                                                                 \
	ARKLIB_PRAGMA_IGNORE ("-Wpedantic")                                                                                \
	({                                                                                                                 \
		sz	 P					 = Pos;                                                                                \
		auto LL					 = &LList;                                                                             \
		bool S					 = false;                                                                              \
		ark_llist_node_t (LL)* N = nullptr;                                                                            \
		$likely (ark_llist_insert_fn (                                                                                 \
					 ark_bit_cast (ark_llist*, LL),                                                                    \
					 ark_bit_cast (ark_llist_node**, &N),                                                              \
					 P,                                                                                                \
					 ark_llist_sizeof (LL),                                                                            \
					 ark_llist_alignof (LL)                                                                            \
				 )) {                                                                                                  \
			N->_payload = (ark_llist_data_t (LL))__VA_ARGS__;                                                          \
			S			= true;                                                                                        \
		}                                                                                                              \
		S;                                                                                                             \
	}) ARKLIB_PRAGMA_POP

// do {
// 	if (Pos == 0) {
// 		ark_llist_push_front (LList, Type, Item_);
// 		break;
// 	} else if (Pos == (LList)->len - 1) {
// 		ark_llist_push_back (LList, Type, Item_);
// 		break;
// 	}
// 	if (ARK_UNLIKELY (Pos < 0 || Pos >= (LList)->len)) {
// 		ARK_WARN (
// 			"ark_llist_get_node: index out of bounds\n\tlinked list "
// 			"len: %zu\n\tindex: %zu",
// 			(size_t)(LList)->len,
// 			(size_t)Pos
// 		);
// 		break;
// 	}
// 	auto ___node__ = ark_llist_make_node (Type, (LList)->allocator, ark_llist_get_node (LList, Pos), Item_);
// 	auto prev	   = ark_llist_get_node (LList, Pos - 1);
// 	prev->next	   = ___node__;
// 	(LList)->len++;
// } while (0)

#define ark_llist_pop_back(LList)                                                                                      \
	do {                                                                                                               \
		if ((LList) && (LList)->len) {                                                                                 \
			auto sc = ark_llist_get_node (LList, (LList)->len - 2);                                                    \
			if ((LList)->allocator._vptr->_dealloc) {                                                                  \
				(LList)->allocator._vptr->_dealloc ((LList)->allocator._ctx, sc->next);                                \
			}                                                                                                          \
			sc->next = nullptr;                                                                                        \
			(LList)->len--;                                                                                            \
		}                                                                                                              \
	} while (0)

#define ark_llist_pop_front(LList)                                                                                     \
	do {                                                                                                               \
		if ((LList) && (LList)->len) {                                                                                 \
			auto first	  = (LList)->head;                                                                             \
			(LList)->head = (LList)->head->next;                                                                       \
			if ((LList)->allocator._vptr->_dealloc) {                                                                  \
				(LList)->allocator._vptr->_dealloc ((LList)->allocator._ctx, first);                                   \
			}                                                                                                          \
			(LList)->len--;                                                                                            \
		}                                                                                                              \
	} while (0)

#define ark_llist_delete(...) ark_pp_concat (ark_llist_delete_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_llist_delete_1(LList)                                                                                      \
	do {                                                                                                               \
		if (LList && (LList)->allocator._vptr->_dealloc) {                                                             \
			auto __curr_ = (LList)->head;                                                                              \
			while ((__curr_ = (LList)->head)) {                                                                        \
				(LList)->head = (LList)->head->next;                                                                   \
				(LList)->allocator._vptr->_dealloc ((LList)->allocator._ctx, __curr_);                                 \
			}                                                                                                          \
			(LList)->head = nullptr;                                                                                   \
			(LList)->len  = 0;                                                                                         \
		}                                                                                                              \
	} while (0)

#define ark_llist_delete_2(LList, Pos)                                                                                 \
	do {                                                                                                               \
		if ((LList) && (LList)->len) {                                                                                 \
			if (Pos == 0) {                                                                                            \
				ark_llist_pop_front (LList);                                                                           \
				break;                                                                                                 \
			} else if (Pos == (LList)->len - 1) {                                                                      \
				ark_llist_pop_back (LList);                                                                            \
				break;                                                                                                 \
			}                                                                                                          \
			auto prev	 = ark_llist_get_node (LList, Pos - 1);                                                        \
			auto deleted = prev->next;                                                                                 \
			prev->next	 = deleted->next;                                                                              \
			if ((LList)->allocator._vptr->_dealloc) {                                                                  \
				(LList)->allocator._vptr->_dealloc ((LList)->allocator._ctx, deleted);                                 \
			}                                                                                                          \
			(LList)->len--;                                                                                            \
		}                                                                                                              \
	} while (0)

#define ark_llist_get_last(LList) ark_llist_get_node (LList, (LList)->len - 1)

#define ark_llist_get(LList, Pos)                                                                                      \
	({                                                                                                                 \
		auto ___node__ = ark_llist_get_node (LList, Pos);                                                              \
		___node__->data;                                                                                               \
	})

#define ark_llist_get_node(LList, Pos)                                                                                 \
	__ark_llist_get_node_ (                                                                                            \
		ark_pp_unique_id (__llist_), ark_pp_unique_id (__pos_), ark_pp_unique_id (__node_), (LList), (Pos)             \
	)

#define __ark_llist_get_node_(LL, P, N, LList, Pos)                                                                    \
	({                                                                                                                 \
		auto LL					 = &LList;                                                                             \
		ark_llist_node_t (LL)* N = nullptr;                                                                            \
		sz P					 = Pos;                                                                                \
		if (Pos < LL->_len) {                                                                                          \
			N = LL->_head;                                                                                             \
			for (sz i = 1; i <= P && N; ++i) {                                                                         \
				N = N->_next;                                                                                          \
			}                                                                                                          \
		}                                                                                                              \
		N;                                                                                                             \
	})

ARKAPI bool ark_llist_insert_fn (
	ark_llist* __noalias__ llist_, ark_llist_node** __nonnull__ data_, sz pos_, sz node_sz_, sz node_align_
) __attr_noexcept__;

#endif /* ARK_COLLECTIONS_LLIST_H_ */
