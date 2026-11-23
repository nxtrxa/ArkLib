#import <ctype.h>

#import "interfaces/arkstring_interface.h"


ARK_BEGIN

ARKEXPORT sz ark_utf8_strlen (CString s_, sz len_, sz* __nullable__ invalid_) __attr_noexcept__ {
	sz i = 0, n = 0, ill = 0;

	while (i < len_) {
		u8 b	= (u8)s_[i];
		sz need = ark_bytes_for_utf8[b];
		n++;

		if (need == 1) {
			i++;
			continue;
		}
		if (need == 0) {
			i++;
			ill++;
			continue;
		}

		// Allowed range of the first continuation byte depends on the lead.
		u8 lo = 0x80, hi = 0xBF;
		switch (b) {
			case 0xE0:
				lo = 0xA0;
				break; // reject overlong 3-byte
			case 0xED:
				hi = 0x9F;
				break; // reject surrogates
			case 0xF0:
				lo = 0x90;
				break; // reject overlong 4-byte
			case 0xF4:
				hi = 0x8F;
				break; // reject > U+10FFFF
			default:
				break;
		}

		sz j = 1;
		for (; j < need; ++j) {
			if (i + j >= len_) break;
			u8 c = (u8)s_[i + j];
			if (c < lo || c > hi) break;
			lo = 0x80;
			hi = 0xBF;
		}
		if (j < need) ill++;
		i += j;
	}
	if (invalid_) *invalid_ = ill;
	return n;
}
