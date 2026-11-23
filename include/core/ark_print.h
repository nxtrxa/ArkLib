#ifndef ARKLIB_PRINT_H_
#define ARKLIB_PRINT_H_

#import <stddef.h>
#import <stdint.h>
#import <stdio.h>

#import "arkdefs.h"

ARK_BEGIN

static constexpr i32 ark_io_print_max_field = INT32_C (4096);
static constexpr i32 ark_io_print_max_prec	= INT32_C (99);

ark_faultdef (ARK_IO_INV_OP, ARK_IO_IVN_FMT, ARK_IO_INV_ARGC, ARK_PRINT_INV_SPEC);

typedef enum : flag_t {
	ARK_PRINT_NONE	   = 0,
	ARK_PRINT_NEW_LINE = 1u << 0,
} ark_io_print_flags;

ARK_CLASS (ark_sink) {
	$fn (int, write) (ark_sink * self_, CString p_, sz n_);
	sz	 __total_;
	bool __dry_;
};

ARK_CLASS (ark_spec) {
	char	 fill, align;
	bool	 plus, zero, alt;
	char	 type;
	unsigned width;
	int		 prec;
};

typedef $fn (int, ark_print_cb) (ark_sink* out_, const ark_spec* spec_, U0* obj_);

ARKAPI fault ark_sink_put (ark_sink* __noalias__ s_, CString p_, sz n_);

// clang-format off
#define __ARK_IO_TAGS_(Macro)                                                                                    \
    Macro (ARK_IO_TT_BOOL, bool)                                                                                       \
    Macro (ARK_IO_TT_CHAR, char)                                                                                       \
    Macro (ARK_IO_TT_INT, int)                                                                                         \
    Macro (ARK_IO_TT_UINT, uint)                                                                                       \
    Macro (ARK_IO_TT_F64, f64)                                                                                         \
    Macro (ARK_IO_TT_F32, f32)                                                                                         \
    Macro (ARK_IO_TT_STR, str)                                                                                         \
    Macro (ARK_IO_TT_PTR, ptr)                                                                                         \
    Macro (ARK_IO_TT_NULL, null)                                                                                       \
    Macro (ARK_IO_TT_USER_DEFINED, user_defined)
// clang-format on

#define __ARK_IO_PRINT_DEF_TAGS_(Tag, ...) Tag,
typedef enum : u8 { ARK_IO_END, __ARK_IO_TAGS_ (__ARK_IO_PRINT_DEF_TAGS_) } __ark_expr_tag_;
#undef __ARK_IO_PRINT_DEF_TAGS_

ARK_CLASS (__ark_expr_) {
	__ark_expr_tag_ tag;
	union {
		bool b;
		i32	 i;
		u32	 u;
		i64	 li;
		u64	 lu;
		f32	 f;
		f64	 lf;
		struct {
			U0*			 obj;
			ark_print_cb fn;
		} ud;
	};
};

#define __ark_io_def_type_constructors_(Typename, Name, Tag, Field)                                                    \
	__decl_static_inline__ __ark_expr_ Name (Typename x) {                                                             \
		return (__ark_expr_) {                                                                                         \
			.tag = Tag, .Field = X,                                                                                    \
		}                                                                                                              \
	}

#define __ARK_IO_PRINT_DEF_(Tag) __ark_io_def_type_constructors_ (__ark_expr_bool_, bool, Tag, b);

ARK_END

#endif /* ARKLIB_PRINT_H_ */
