#import "__arklib_expect_.h"

#import <__stdarg_va_arg.h>
#import <__stdarg_va_copy.h>
#import <stdio.h>

ARK_BEGIN

thread_local ark_internal_class (fault_calle_site_info) fault_rec;

ARKAPI __decl_overloadable__ __decl_cold__ __decl_noinline__ u0 ark_record_fault (
	CString __noalias__ file_,
	CString __noalias__ fnsig_,
	u32					line_,
	CString __noalias__ to_str_,
	fault				value_,
	CString __noalias__ fmt_,
	...
) {
	fault_rec = (ark_internal_class (fault_calle_site_info)) {
		._to_str = to_str_,
		._file	 = file_,
		._func	 = fnsig_,
		._line	 = line_,
		._errno	 = errno,
		._value	 = value_,
	};
	va_list va;
	va_start (va);

	vsnprintf (fault_rec._msg, ARK_EXPECT_MSG_BUFFER_SZ, fmt_, va);

	va_end (va);
}

ARKEXPORT __decl_overloadable__ u0
ark_record_fault (CString file_, CString fnsig_, u32 line_, CString to_str_, fault value_) {
	fault_rec = (ark_internal_class (fault_calle_site_info)) {
		._to_str = to_str_,
		._file	 = file_,
		._func	 = fnsig_,
		._line	 = line_,
		._errno	 = errno,
		._value	 = value_,
		._msg	 = "",
	};
}

ARKEXPORT ark_internal_class (fault_calle_site_info) * ark_fault_record (u0) {
	return &fault_rec;
}

ARK_END
