#ifndef ARKLIB_IO_PRINT_H_
#define ARKLIB_IO_PRINT_H_

#import "arkdefs.h"
#import "arkstring_types.h"

ARK_BEGIN

static constexpr u32 ARK_IO_PRINT_MAX_FIELD = UINT32_C (4096);
static constexpr u32 ARK_IO_PRINT_MAX_PREC	= UINT32_C (99);
static constexpr u32 ARK_IO_STAGE_SIZE		= UINT32_C (993);

/* ---- errors / flags ----------------------------------------------------
 */

ark_faultdef (
	ARK_IO_BAD_SINK,
	ARK_IO_BADFMT,
	ARK_IO_IVARGC,
	ARK_IO_IVSPEC,
	ARK_IO_WRITE_FAILED,
	ARK_IO_SNPRINT_OOM_BUFFER,
	ARK_IO_NULL_DATA,
	ARK_IO_BAD_WCSTR
);

typedef ark_expect (ARK_IO_WRITTEN, sz) ark_io_print_expect;

typedef enum ark_io_print_flags : flag_t {
	ARK_IO_PF_NONE	  = 0,
	ARK_IO_PF_NEWLINE = 1u << 0,
} ark_io_print_flags;

/*
 * sink: where bytes go
 */
ARK_CLASS (ark_io_sink) {
	fault (*write) (ark_io_sink* _self, CString _p, usz _n); /* whole chunks as input */
	sz	  _total;											 /* logical bytes accepted */
	bool  _dry;												 /* engine-internal: validation pass */
	bool  _buffered;										 /* memory sinks: skip staging (write is just a memcpy) */
	char* _stage;											 /* owned by the outermost `ark_io_sink_print` call */
	usz	  _staged;
};

/*
 * format spec: {:[[fill]align][+][#][0][width][.prec][type]}
 */
ARK_CLASS (ark_io_spec) {
	char _fill, _align; /* align: '<' '>' '^', 0 = per-type default */
	bool _plus, _zero, _alt;
	char _type; /* 0 = default for the argument's type      */
	u32	 _width;
	i32	 _prec; /* -1 = unset                               */
};

typedef $fn (fault, ark_io_formatter_fn_t) (ark_io_sink* _self, const ark_io_spec* spec_, U0* obj_);

ARKAPI fault ark_io_sink_flush (ark_io_sink* _s);

/*
 * Counted write for custom sinks / user callbacks. Returns 0 or
 * ARK_PRINT_ERR_IO.
 */
ARKAPI fault ark_io_sink_put (ark_io_sink* __noalias__ s, CString p, usz n);


/* ---- tagged value ------------------------------------------------------ */

// clang-format off
#define ARK_IO_TEMPLATES(Macro, Specials)                                              \
	Macro (__ark_io_bool_fn_, bool, ARK_IO_TT_BOOL, b)                                 \
	Macro (__ark_io_char_fn_, char, ARK_IO_TT_CHAR, c)                                 \
	Macro (__ark_io_int_fn_, i64, ARK_IO_TT_INT, i)                                    \
    Macro (__ark_io_uint_fn_, u64, ARK_IO_TT_UINT, u)                                  \
	Macro (__ark_io_i128_fn_, i128, ARK_IO_TT_I128, lld)                               \
    Macro (__ark_io_u128_fn_, u128, ARK_IO_TT_U128, llu)                               \
	Macro (__ark_io_float_fn_, f64, ARK_IO_TT_FLOAT, f)                                \
	Macro (__ark_io_cstr_fn_, CString, ARK_IO_TT_CSTR, cs)                             \
	Macro (__ark_io_wcstr_fn_, WCString, ARK_IO_TT_WCSTR, wcs)                         \
	Macro (__ark_io_ptr_fn_, U0*, ARK_IO_TT_PTR, p)                                    \
    ark_pp_if(Specials,                                                                \
	Macro (__ark_io_null_fn_, nullptr_t, ARK_IO_TT_NULL, n)                            \
	Macro (                                                                            \
        __ark_io_custom_fn_,                                                           \
        struct { U0* _obj; ark_io_formatter_fn_t printer; },                           \
        ARK_IO_TT_CUSTOM,                                                              \
        g)                                                                             \
	Macro (__ark_io_strn_fn_, struct {CString data; sz len;}, ARK_IO_TT_STRN, sn)      \
	Macro (__ark_io_wstrn_fn_, struct {WCString data; sz len;}, ARK_IO_TT_WSTRN, wsn)  \
    )
// clang-format on

#define ARK_IO_DEF_TAGS(_, __, Tag, ___) Tag,
typedef enum : i8 { ARK_IO_TT_SENTINEL = -1, ARK_IO_TEMPLATES (ARK_IO_DEF_TAGS, 1) } ark_io_expr_tag;
#undef ARK_IO_DEF_TAGS

#define ARK_IO_DEF_UNION_FIELDS(_, Typename, __, Field) Typename Field;
ARK_CLASS (ark_io_expr) {
	ark_io_expr_tag tag;
	union {
		ARK_IO_TEMPLATES (ARK_IO_DEF_UNION_FIELDS, 1)
	};
};
#undef ARK_IO_DEF_UNION_FIELDS

#define ARK_IO_TYPE_CONSTRUCTOR(Name, Typename, Tag, Field)                                                            \
	__decl_static_inline__ ark_io_expr Name (Typename x_) {                                                            \
		return (ark_io_expr) {                                                                                         \
			.tag   = Tag,                                                                                              \
			.Field = x_,                                                                                               \
		};                                                                                                             \
	}

ARK_IO_TEMPLATES (ARK_IO_TYPE_CONSTRUCTOR, 0)

__decl_static_inline__ ark_io_expr __ark_io_expr_fn_ (ark_io_expr x_) {
	return x_;
}

__decl_static_inline__ ark_io_expr __ark_io_null_fn_ (nullptr_t) {
	return (ark_io_expr) {
		.tag = ARK_IO_TT_NULL,
	};
}

__decl_static_inline__ ark_io_expr __ark_io_custom_fn_ (U0* obj_, ark_io_formatter_fn_t fmtr_) {
	return (ark_io_expr) {
		.tag = ARK_IO_TT_CUSTOM,
		.g	 = {obj_, fmtr_},
	};
}

__decl_static_inline__ ark_io_expr __ark_io_strn_fn_ (CString s_, sz n_) {
	return (ark_io_expr) {
		.tag = ARK_IO_TT_STRN,
		.sn	 = {s_, n_},
	};
}

__decl_static_inline__ ark_io_expr __ark_io_wstrn_fn_ (WCString s_, sz n_) {
	return (ark_io_expr) {
		.tag = ARK_IO_TT_WSTRN,
		.wsn = {s_, n_},
	};
}


#define ark_io_str_adapter(Typename)                                                                                   \
	__decl_static_inline__ ark_io_expr ark_pp_concat (__ark_io_, Typename, _fn_) (Typename s_) {                       \
		return __ark_io_strn_fn_ ((CString)s_._data, s_._len);                                                         \
	}

#define ark_io_wstr_adapter(Typename)                                                                                  \
	__decl_static_inline__ ark_io_expr ark_pp_concat (__ark_io_, Typename, _fn_) (Typename s_) {                       \
		return __ark_io_wstrn_fn_ ((WCString)s_._data, s_._len);                                                       \
	}


ARK_STRING_TYPES (ark_io_str_adapter)
ARK_WSTRING_TYPES (ark_io_wstr_adapter)

#define ark_io_fmt(Obj, Formatter) __ark_io_custom_fn_ ((Obj), (Formatter))

/* Extension hook: #define ARK_IO_PRINT_EXTRA_TYPES , Typename: dispatcher
 */
#ifndef ARK_IO_PRINT_EXTRA_TYPES
	#define ARK_IO_PRINT_EXTRA_TYPES
#endif

/* No `default:`. An unsupported type is a hard compile error.
 *
 * NOTE: `i32 *` is interpreted as a wide string.
 */
// clang-format off
#define ark_io_dispatch(X)                                                                                             \
	$typeswitch ((X),                                                                                                  \
		ark_io_expr: __ark_io_expr_fn_,                                                                                \
		bool: __ark_io_bool_fn_,                                                                                       \
		char: __ark_io_char_fn_,                                                                                       \
		schar: __ark_io_int_fn_,                                                                                       \
        i16: __ark_io_int_fn_,                                                                                         \
        i32: __ark_io_int_fn_,                                                                                         \
        i64: __ark_io_int_fn_,                                                                                         \
        i128: __ark_io_int_fn_,                                                                                        \
		uchar: __ark_io_uint_fn_,                                                                                      \
        u16: __ark_io_uint_fn_,                                                                                        \
        u32: __ark_io_uint_fn_,                                                                                        \
		u64: __ark_io_uint_fn_,                                                                                        \
        u128: __ark_io_uint_fn_,                                                                                       \
        long long: __ark_io_int_fn_,                                                                                   \
        unsigned long long: __ark_io_uint_fn_,                                                                         \
		f32: __ark_io_float_fn_,                                                                                       \
        f64: __ark_io_float_fn_,                                                                                       \
		cstring: __ark_io_cstr_fn_,                                                                                    \
        CString: __ark_io_cstr_fn_,                                                                                    \
        wcstring: __ark_io_wcstr_fn_,                                                                                  \
        WCString: __ark_io_wcstr_fn_,                                                                                  \
        ark_string: __ark_io_ark_string_fn_,                                                                           \
        ark_zstring: __ark_io_ark_zstring_fn_,                                                                         \
        ark_bstring: __ark_io_ark_bstring_fn_,                                                                         \
        ark_string_view: __ark_io_ark_string_view_fn_,                                                                 \
        ark_osstring: __ark_io_ark_osstring_fn_,                                                                       \
        ark_wstring: __ark_io_ark_wstring_fn_,                                                                         \
        ark_wstring_view: __ark_io_ark_wstring_view_fn_,                                                               \
		u0 *: __ark_io_ptr_fn_,                                                                                        \
        U0 *: __ark_io_ptr_fn_,                                                                                        \
		nullptr_t: __ark_io_null_fn_ ARK_IO_PRINT_EXTRA_TYPES) (X)
// clang-format on

/*
 * Public symbols
 */
/**
 *  @name  `ark_io_emit`
 *  @kind   function-macro (function wrapper)
 *  @brief  emit text to SINK. usefull for user-defined printers.
 *
 *  @param  Sink [ark_io_sink*] : target sink.
 *  @param  Args [generic]      : variadic arguments to print.
 *
 *  @return fault value
 **/
#define ark_io_emit(Sink, ...) ark_io_emit_fn ((Sink), nullptr, __ark_io_pack_args_ (__VA_ARGS__))

/**
 *  @name  `ark_io_emitf`
 *  @kind   function-macro (function wrapper)
 *  @brief  emit formatted text to SINK. usefull for user-defined printers.
 *
 *  @param  Sink [ark_io_sink*] : target sink.
 *  @param  Fmt  [CString]      : string format.
 *  @param  Args [generic]      : variadic arguments to print.
 *
 *  @return [fault] : 0 on success or a negative value on error
 **/
#define ark_io_emitf(Sink, Fmt, ...) ark_io_emit_fn ((Sink), (Fmt), __ark_io_pack_args_ (__VA_ARGS__))

/**
 * @name  ark_fprint
 * @kind  function-macro (function wrapper)
 * @brief print to STREAM.
 *
 * @param Stream         : target stream e.g stdout, stderr, etc.
 * @param Args <generic> : variadic arguments to print.
 *
 * @return [ark_io_print_expect] : total bytes written to STREAM or a fault.
 **/
#define ark_fprint(Stream, ...) ark_io_fprint_fn ((Stream), ARK_IO_PF_NONE, nullptr, __ark_io_pack_args_ (__VA_ARGS__))

/**
 * @name  ark_fprint
 * @kind  function-macro (function wrapper)
 * @brief print to STREAM.
 *
 * @param Stream         : target stream e.g stdout, stderr, etc.
 * @param Args <generic> : variadic arguments to print
 **/
#define ark_fprintn(Stream, ...)                                                                                       \
	ark_io_fprint_fn ((Stream), ARK_IO_PF_NEWLINE, nullptr, __ark_io_pack_args_ (__VA_ARGS__))

#define ark_fprintf(Stream, Fmt, ...)                                                                                  \
	ark_io_fprint_fn ((Stream), ARK_IO_PF_NONE, (Fmt), __ark_io_pack_args_ (__VA_ARGS__))

#define ark_fprintfn(Stream, Fmt, ...)                                                                                 \
	ark_io_fprint_fn ((Stream), ARK_IO_PF_NEWLINE, (Fmt), __ark_io_pack_args_ (__VA_ARGS__))

/* stdout */
#define ark_print(...)		  ark_fprint (stdout, __VA_ARGS__)
#define ark_printn(...)		  ark_fprintn (stdout, __VA_ARGS__)
#define ark_printf(Fmt, ...)  ark_fprintf (stdout, Fmt, __VA_ARGS__)
#define ark_printfn(Fmt, ...) ark_fprintfn (stdout, Fmt, __VA_ARGS__)

/* stderr */
#define ark_eprint(...)		   ark_fprint (stderr, __VA_ARGS__)
#define ark_eprintn(...)	   ark_fprintn (stderr, __VA_ARGS__)
#define ark_eprintf(Fmt, ...)  ark_fprintf (stderr, Fmt, __VA_ARGS__)
#define ark_eprintfn(Fmt, ...) ark_fprintfn (stderr, Fmt, __VA_ARGS__)

/* buffer */
#define ark_snprint(B, N, ...) ark_io_snprint_fn ((B), (N), ARK_IO_PF_NONE, nullptr, __ark_io_pack_args_ (__VA_ARGS__))
#define ark_snprintn(B, N, ...)                                                                                        \
	ark_io_snprint_fn ((B), (N), ARK_IO_PF_NEWLINE, nullptr, __ark_io_pack_args_ (__VA_ARGS__))
#define ark_snprintf(B, N, Fmt, ...)                                                                                   \
	ark_io_snprint_fn ((B), (N), ARK_IO_PF_NONE, (Fmt), __ark_io_pack_args_ (__VA_ARGS__))
#define ark_snprintfn(B, N, Fmt, ...)                                                                                  \
	ark_io_snprint_fn ((B), (N), ARK_IO_PF_NEWLINE, (Fmt), __ark_io_pack_args_ (__VA_ARGS__))


ARKAPI fault
ark_io_emit_fn (ark_io_sink* __noalias__ _s, CString __restrict__ _fmt, sz _n, ark_variadic (ark_io_expr, _n));

ARKAPI ark_io_print_expect ark_io_sink_print (
	ark_io_sink* __noalias__ _s,
	ark_io_print_flags		 _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
);

ARKAPI ark_io_print_expect ark_io_fprint_fn (
	FILE* __noalias__  _f,
	ark_io_print_flags _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
);

/* Returns bytes that WOULD be written (snprintf semantics), or a negative
 * ark_print_err. */
ARKAPI ark_io_print_expect ark_io_snprint_fn (
	char* __nullable__ _buff,
	sz				   _cap,
	ark_io_print_flags _fl,
	CString __restrict__ _fmt,
	sz _n,
	ark_variadic (ark_io_expr, _n, _args)
);


#define __ark_io_pack_args_(...)                                                                                       \
	ark_variadic_args (                                                                                                \
		ark_io_expr, __VA_OPT__ (ark_pp_map (ark_io_dispatch, __VA_ARGS__), ) {.tag = ARK_IO_TT_SENTINEL}              \
	)

ARK_END

#endif /* ARKLIB_IO_PRINT_H_ */
