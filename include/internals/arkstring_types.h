#ifndef ARKLIB_STRING_TYPES_H_
#define ARKLIB_STRING_TYPES_H_

#import "collections/arkdarray.h"
#import "collections/arkslice.h"
#import "math/arkpair.h"

/*------------------------------------------------------------------------------
 * Mutable -> can modify size in memory.
 *
 * Name                 Owned   Mutable  Null terminated  Specialized _allocator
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
	sz			  _len; /* excludes null terminator */
	cstring _data __attr_counted_by__ (_len);
	sz			  _capacity;
	ark_allocator _allocator;
};

ARK_CLASS (ark_zstring) {
	sz			  _len; /* excludes null terminator */
	cstring _data __attr_counted_by__ (_len);
	sz			  _capacity;
	ark_allocator _allocator;
};

ARK_CLASS (ark_wstring) {
	sz			   _len; /* excludes null terminator */
	wcstring _data __attr_counted_by__ (_len);
	sz			   _capacity;
	ark_allocator  _allocator;
};

ARK_CLASS (ark_osstring) {
	sz				_len; /* excludes null terminator */
	oscstring _data __attr_counted_by__ (_len);
	sz				_capacity;
	ark_allocator	_allocator;
};

ARK_CLASS (ark_bstring) {
	sz			  _len;
	cstring _data __attr_counted_by__ (_len);
};

ARK_CLASS (ark_string_view) {
	sz			  _len;
	CString _data __attr_counted_by__ (_len);
};

ARK_CLASS (ark_wstring_view) {
	sz			   _len;
	WCString _data __attr_counted_by__ (_len);
};

// clang-format off

#if ARK_OSSTRING_IS_WIDE
#define ARK_STRING_TYPES(Macro)                                                                                          \
	Macro (ark_string)	                                                                                                 \
	Macro (ark_zstring)	                                                                                                 \
    Macro (ark_bstring)		                                                                                             \
    Macro (ark_string_view)

#define ARK_WSTRING_TYPES(Macro)                                                                                         \
    Macro (ark_osstring)                                                                                                 \
    Macro (ark_wstring)	                                                                                                 \
    Macro (ark_wstring_view)
#else
#define ARK_STRING_TYPES(Macro)                                                                                          \
	Macro (ark_string)	                                                                                                 \
	Macro (ark_zstring)	                                                                                                 \
    Macro (ark_bstring)		                                                                                             \
    Macro (ark_string_view)                                                                                              \
    Macro (ark_osstring)                                                                                                 \

#define ARK_WSTRING_TYPES(Macro)                                                                                         \
    Macro (ark_wstring)	                                                                                                 \
    Macro (ark_wstring_view)
#endif

// clang-format on

#endif /* ARKLIB_STRING_TYPES_H_ */
