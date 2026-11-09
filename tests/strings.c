#import "arklib.h"

ARK_BEGIN

typedef struct {
	f32 a;
	f32 f;
} data_t;

ARK_CLASS (ark_utf8str) {
	ark_darray (sz) _offsets;
	ark_class_iterable_member (CString, _utf8);
	sz _len;
};

typedef ark_expect (ARK_UTF8STR, ark_utf8str) ark_expect_utf8str;

ark_expect_utf8str ark_make_utf8str (CString utf8_) {
	ark_darray (sz) offsets = ark_propagate_unexpected (ARK_UTF8STR, ark_make_darray (sz));
	sz len					= ARK_STRLEN (utf8_);
	for (sz i = 0; i != len;) {
		sz clen	 = ark_bytes_for_utf8[(u8)*utf8_];
		i		+= clen;
		ark_darray_push_back (offsets, clen);
	}
	return ark_expected (ARK_UTF8STR, (ark_utf8str) {._offsets = offsets, ._utf8 = utf8_, ._len = len});
}

u0 ark_destroy_utf8str (ark_utf8str* __noalias__ utf8_) {
	ark_destroy_darray (utf8_->_offsets);
}

u0 ark_utf8str_print (ark_utf8str utf8_) {
	ark_string_view sv	  = ark_make_string_view (utf8_._utf8);
	sz				start = 0;
	$foreach (off $in_darray (utf8_._offsets)) {
		printf ("%*.s", (int)*off, utf8_._utf8 + start);
		start += *off;
	}
}

int main () {
	ark_utf8str utf8 = ark_make_utf8str ("Ħಪ摤").unwrap;
	ark_utf8str_print (utf8);


	return 0;
}
