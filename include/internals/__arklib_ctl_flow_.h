#ifndef ARK_INTERNALS_CTL_FLOW_H_
#define ARK_INTERNALS_CTL_FLOW_H_

#import "__arklib_features_.h"

ARK_BEGIN

#define ark_raii(Typename) __attr_cleanup__ (ark_pp_concat (Typename, _cleanup)) Typename

#define ark_bit_cast(Typename, EXPR) ARK_BIT_CAST (Typename, EXPR)

#define $if(COND, THEN, ELSE) ARK_CHOOSE_EXPR ((COND), (THEN), (ELSE))

#define $likely(...) if (ARK_EXPECT (!!(__VA_ARGS__), true))

#define $unlikely(...) if (ARK_EXPECT (!!(__VA_ARGS__), false))

#define $for(I, N, ...) for (typeof_unqual (N) (I) = 0; (I) < (N)__VA_ARGS__; ++(I))

#define $rfor(I, N, ...) for (typeof_unqual (N) (I) = (N); (I) >= (N)__VA_ARGS__; --(I))

#define $fn(RET_TYPE, ID) RET_TYPE (*ID)

/* Member Access */
#define ark_get_member(STRUCT, OBJ_PTR, MEMBER_TYPE, MEMBER) (MEMBER_TYPE*)((u8*)(OBJ_PTR) + offsetof (STRUCT, MEMBER))

#define ark_exchange(PTR, NEW_VALUE) __ark_exchange_ (ark_pp_unique_id (__old_), (PTR), (NEW_VALUE))
#define __ark_exchange_(O, PTR, NEW_VALUE)                                                                             \
	({                                                                                                                 \
		auto O = *VAR;                                                                                                 \
		*VAR   = NEW_VALUE;                                                                                            \
		O;                                                                                                             \
	})

#define ark_atomic_exchange(PTR, NEW_VALUE) __ark_atomic_exchange_ (ark_pp_unique_id (__old_), (PTR), (NEW_VALUE))
#define __ark_atomic_exchange_(O, PTR, NEW_VALUE)                                                                      \
	({                                                                                                                 \
		auto O = __sync_swap (PTR, NEW_VALUE);                                                                         \
		O;                                                                                                             \
	})

#define ark_move(PTR) ark_exchange (PTR, (typeof (*(PTR))) {0})

/* Iteration Protocols */
#define __ARK_DEF_FROM_MACRO_(Obj, Begin, End) Begin (Obj), End (Obj)
#define ARK_DEF_FROM_MACRO(Obj, Typename)                                                                              \
	__ARK_DEF_FROM_MACRO_ (Obj, ark_pp_concat (Typename, _begin), ark_pp_concat (Typename, _end))

#define __ARK_DEF_IN_MACRO_(Obj, Begin, End) , Begin (Obj), End (Obj)
#define ARK_DEF_IN_MACRO(Obj, Typename)                                                                                \
	__ARK_DEF_IN_MACRO_ (Obj, ark_pp_concat (Typename, _begin), ark_pp_concat (Typename, _end))

#define ark_class_iterable_member(Type, Name, ...)                                                                     \
	union {                                                                                                            \
		const Type __ark_citerable_member_ __VA_ARGS__;                                                                \
		Type __ark_iterable_member_		   __VA_ARGS__;                                                                \
		Type items						   __VA_ARGS__;                                                                \
		Type data						   __VA_ARGS__;                                                                \
		Type Name						   __VA_ARGS__;                                                                \
	}

#define ark_class_lenght_member(Type, Name, ...)                                                                       \
	union {                                                                                                            \
		Type __ark_lenght_member_ __VA_ARGS__;                                                                         \
		Type lenght				  __VA_ARGS__;                                                                         \
		Type count				  __VA_ARGS__;                                                                         \
		Type size				  __VA_ARGS__;                                                                         \
		Type len				  __VA_ARGS__;                                                                         \
		Type Name				  __VA_ARGS__;                                                                         \
	}

#define ark_class_capacity_member(Type, Name, ...)                                                                     \
	union {                                                                                                            \
		Type __ark_capacity_member_ __VA_ARGS__;                                                                       \
		Type capacity				__VA_ARGS__;                                                                       \
		Type cap					__VA_ARGS__;                                                                       \
		Type Name					__VA_ARGS__;                                                                       \
	}

#define ark_class_head_member(Type, Name, ...)                                                                         \
	union {                                                                                                            \
		const Type __ark_chead_member_ __VA_ARGS__;                                                                    \
		Type __ark_head_member_		   __VA_ARGS__;                                                                    \
		Type first					   __VA_ARGS__;                                                                    \
		Type Name					   __VA_ARGS__;                                                                    \
	}

#define ark_class_tail_member(Type, Name, ...)                                                                         \
	union {                                                                                                            \
		const Type __ark_ctail_member_ __VA_ARGS__;                                                                    \
		Type __ark_tail_member_		   __VA_ARGS__;                                                                    \
		Type last					   __VA_ARGS__;                                                                    \
		Type Name					   __VA_ARGS__;                                                                    \
	}

#define ark_class_payload_member(Type, Name, ...)                                                                      \
	union {                                                                                                            \
		Type __ark_data_member_ __VA_ARGS__;                                                                           \
		Type value				__VA_ARGS__;                                                                           \
		Type data				__VA_ARGS__;                                                                           \
		Type item				__VA_ARGS__;                                                                           \
		Type payload			__VA_ARGS__;                                                                           \
		Type Name				__VA_ARGS__;                                                                           \
	}

#define ark_class_next_member(Type, Name, ...)                                                                         \
	union {                                                                                                            \
		Type __ark_next_member_ __VA_ARGS__;                                                                           \
		Type Name				__VA_ARGS__;                                                                           \
	}

#define ark_class_prev_member(Type, Name, ...)                                                                         \
	union {                                                                                                            \
		Type __ark_prev_member_ __VA_ARGS__;                                                                           \
		Type Name				__VA_ARGS__;                                                                           \
	}

#define $foreach(...) ark_pp_concat (ark_foreach_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_foreach_2(Elem, CArray)                                                                                    \
	for (size_t __index_ = 0, __keep_ = 1; __keep_ && __index_ < countof (CArray); __keep_ = !__keep_, __index_++)     \
		for (auto(Elem) = (CArray) + __index_; __keep_; __keep_ = !__keep_)

#define ark_foreach_3(Elem, Begin, End) for (auto(Elem) = (Begin); (Elem) != (End); ++(Elem))

#define ark_foreach_4(Idx, Elem, Begin, End)                                                                           \
	for (ptrdiff_t (Idx) = 0, __keep_ = 1; __keep_ && (Idx) < (ptrdiff_t)(End - Begin); __keep_ = !__keep_, ++(Idx))   \
		for (auto(Elem) = (Begin) + (Idx); __keep_; __keep_ = !__keep_)

#define $rforeach(...) ark_pp_concat (ark_foreach_r_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_foreach_r_2(Elem, CArray)                                                                                  \
	for (size_t i = countof (CArray) - 1, __keep_ = 1; __keep_ && i > 0; __keep_ = !__keep_, --i)                      \
		for (auto(Elem) = (CArray)[i]; __keep_; __keep_ = !__keep_)

#define ark_foreach_r_3(Elem, Begin, End) for (auto(Elem) = (End) - 1; (Elem) != (Begin); --(Elem))

#define ark_foreach_r_4(Idx, Elem, Begin, End)                                                                         \
	for (ptrdiff_t (Idx) = (ptrdiff_t)(End - Begin) - 1, __keep_ = 1; __keep_ && (Idx) > 0;                            \
		 __keep_ = !__keep_, --(Idx))                                                                                  \
		for (auto(Elem) = (Begin) + (Idx); __keep_; __keep_ = !__keep_)

#define $llfor(...) ark_pp_concat (ark_ll_for_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_ll_for_2(Node, Head) for (auto(Node) = (Head); (Node); (Node) = (Node)->__ark_next_member_)

#define ark_ll_for_3(Node, Head, NextMember) for (auto(Node) = (Head); (Node); (Node) = (Node)->NextMember)

#define $llforeach(...) ark_pp_concat (ark_ll_foreach_, ark_pp_nargs (__VA_ARGS__)) (__VA_ARGS__)

#define ark_ll_foreach_2(Item, LList)                                                                                  \
	for (bool __break_ = false, __once_ = true; __once_; __once_ = false)                                              \
		for (auto __node_ = (LList).__ark_head_member_; __node_ && !__break_; __node_ = __node_->__ark_next_member_)   \
			for (auto Item = &__node_->__ark_data_member_; Item && (__break_ = true); Item = nullptr, __break_ = false)

#define ark_ll_foreach_3(Idx, Item, LList)                                                                             \
	for (sz __break_ = 0, __once_ = 1, (Idx) = 0; __once_; __once_ = 0)                                                \
		for (auto __node_ = (LList).__ark_head_member_; __node_ && !__break_;                                          \
			 __node_	  = __node_->__ark_next_member_, ++(Idx))                                                      \
			for (auto Item = &__node_->__ark_data_member_; Item && (__break_ = true); Item = nullptr, __break_ = false)

#define $llcforeach(Item, LList)                                                                                       \
	for (bool __break_ = false, __once_ = true; __once_; __once_ = false)                                              \
		for (auto __node_ = (LList).__ark_chead_member_; __node_ && !__break_; __node_ = __node_->__ark_next_member_)  \
			for (auto Item = &__node_->__ark_data_member_; Item && (__break_ = true); Item = nullptr, __break_ = false)


ARK_END

#endif /* ARK_INTERNALS_CTL_FLOW_H_ */
