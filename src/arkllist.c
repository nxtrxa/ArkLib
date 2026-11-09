#import "collections/arkllist.h"


ARKEXPORT bool ark_llist_insert_fn (
	ark_llist* __noalias__ llist_, ark_llist_node** __noalias__ node_, sz pos_, sz node_sz_, sz node_align_
) {
	$assert_internal (pos_ >= 0 && pos_ <= llist_->_len - 1, "out of bounds access");
	ark_llist_node* node = ark_allocator_alloc (llist_->_allocator, node_sz_, node_align_);
	if (!node) return false;

	ark_llist_node* prev = nullptr;
	ark_llist_node* next = nullptr;


	auto curr = ark_llist_get_node (*llist_, pos_);

	if (!curr && !curr->_prev) {
		llist_->_head = node;
		llist_->_tail = node;
		*node_		  = node;
		llist_->_len++;
		return true;
	}

	if (pos_ == llist_->_len - 1) {
		next		  = nullptr;
		llist_->_tail = node;
	} else if (pos_ == 0) {
		prev		  = nullptr;
		next		  = ark_llist_get_node (*llist_, pos_ + 1);
		llist_->_head = node;
	} else {
		prev		= ark_llist_get_node (*llist_, pos_ - 1);
		next		= ark_llist_get_node (*llist_, pos_ + 1);
		prev->_next = node;
	}

	*node = (ark_llist_node) {
		._prev = prev,
		._next = next,
	};

	*node_ = node;
	llist_->_len++;
	return true;
}
