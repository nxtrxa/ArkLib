#import "__arklib_expect_.h"

thread_local ark_internal_class (fault_calle_site_info) fault_rec;

ARKEXPORT u0 ark_record_fault (CString file_, CString fnsig_, u32 line_, CString msg_, CString to_str_, fault value_) {
	fault_rec = (ark_internal_class (fault_calle_site_info)) {
		._to_str = to_str_,
		._file	 = file_,
		._func	 = fnsig_,
		._line	 = line_,
		._msg	 = msg_,
		._errno	 = errno,
		._value	 = value_,
	};
}

ARKEXPORT ark_internal_class (fault_calle_site_info) * ark_fault_record (u0) {
	return &fault_rec;
}
