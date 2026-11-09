#ifndef ARKLIB_GLOBALS_DARRAY_H_
#define ARKLIB_GLOBALS_DARRAY_H_

#import "interfaces/arkallocator_interface.h"

ARKAPI __decl_nodiscard__ ark_allocator arkstd_darray_allocator (u0) __attr_noexcept__;

ARKAPI __decl_nodiscard__ sz arkstd_darray_init_capacity (u0) __attr_noexcept__;

ARKAPI __decl_nodiscard__ sz arkstd_darray_growth_factor (u0) __attr_noexcept__;

#endif /* ARKLIB_GLOBALS_DARRAY_H_ */
