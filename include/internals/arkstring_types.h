#ifndef ARKLIB_STRING_TYPES_H_
#define ARKLIB_STRING_TYPES_H_

#import "collections/arkdarray.h"
#import "collections/arkslice.h"
#import "math/arkpair.h"

/*------------------------------------------------------------------------------
 * Mutable -> can modify size in memory.
 *
 * Name                 Owned   Mutable  Null terminated  Specialized allocator
 *
 * ark_string           Yes     Yes      No               Yes
 * ark_bstring          Yes     No       No               No
 * ark_zstring          Yes     Yes      Yes              Yes
 * ark_wstring          Yes     Yes      No               Yes
 * ark_wbstring         Yes     No       No               No
 * ark_wzstring         Yes     Yes      Yes              Yes
 * ark_osstring         Yes     Yes      No               Yes
 * ark_string_view      No      No       No               No
 * ark_wstring_view     No      No       No               No
------------------------------------------------------------------------------*/

ARK_CLASS (ark_string) {
	sz			  _capacity;
	sz			  _len; /* excludes null terminator */
	cstring _data __attr_counted_by__ (_capacity);
	ark_allocator _allocator;
};

ARK_CLASS (ark_bstring) {
	cstring _data;
	sz		_len;
};

ARK_CLASS (ark_zstring) {
	cstring		  data;
	sz			  len;
	sz			  capacity;
	ark_allocator allocator;
};

ARK_CLASS (ark_wstring) {
	wcstring	  data;
	sz			  len;
	sz			  capacity;
	ark_allocator allocator;
};

ARK_CLASS (ark_osstring) {
	oscstring	  data;
	sz			  len;
	sz			  capacity;
	ark_allocator allocator;
};

ARK_CLASS (ark_string_view) {
	sz			  _len;
	CString _data __attr_counted_by__ (_len);
};

ARK_CLASS (ark_wstring_view) {
	sz			   _len;
	WCString _data __attr_counted_by__ (_len);
};


#endif /* ARKLIB_STRING_TYPES_H_ */
