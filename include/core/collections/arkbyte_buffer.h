#ifndef ARKLIB_COLLECTION_BYTE_BUFFER_H_
#define ARKLIB_COLLECTION_BYTE_BUFFER_H_

#import "arkdefs.h"

ARK_CLASS (ark_byte_buffer) {
	sz		  _len;
	u8* _data __attr_counted_by__ (_len);
};

#endif /* ARKLIB_COLLECTION_BYTE_BUFFER_H_ */
