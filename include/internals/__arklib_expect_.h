#ifndef ARKLIB_INTERNALS_EXPECT_H_
#define ARKLIB_INTERNALS_EXPECT_H_

#import <err.h>
#import <errno.h>
#import <error.h>

#import "__arklib_attributes_.h"
#import "__arklib_crt_.h"
#import "__arklib_features_.h"
#import "__arklib_ppmanip_.h"
#import "__arklib_type_traits_.h"
#import "__arklib_types_.h"

ARK_BEGIN

#define ARK_EXPECT_MSG_BUFFER_SZ 128

enum : fault {
	$NOP	 = -1,
	$SUCCESS = 0,
};

ARK_INTERNAL_CLASS (fault_calle_site_info) {
	CString _to_str;
	CString _file;
	CString _func;
	char	_msg[ARK_EXPECT_MSG_BUFFER_SZ];
	fault	_value;
	u32		_line;
	int		_errno;
};

/*
 * Declare an enum of fault values
 */
#define ark_faultdef(...)		enum : fault { ark_pp_foreach (__ark_def_fault_, __VA_ARGS__) }
#define __ark_def_fault_(Fault) Fault = __COUNTER__ + 1,

#define ark_expect_t(Ctx) struct ark_pp_concat (Ctx, _EXPECT)

#define ark_raise_fault(FaultObj) ark_internal_class (fault_calle_site_info) * (FaultObj) = ark_fault_record ()

#define ark_expect_on_success(Fault) $likely ((Fault) == $SUCCESS)

#define ark_expect_on_fault(Fault) $unlikely ((Fault) != $SUCCESS)

#define ark_expect(Ctx, ExpecType)                                                                                     \
	__decl_nodiscard__ ark_expect_t (Ctx) {                                                                            \
		fault	  _fault;                                                                                              \
		ExpecType unwrap;                                                                                              \
	}

#define ark_expected(Ctx, ...)                                                                                         \
	(ark_expect_t (Ctx)) {                                                                                             \
		.unwrap = __VA_ARGS__,                                                                                         \
	}

#define ark_unexpected(Ctx, Fault, ...)                                                                                \
	({                                                                                                                 \
		ark_record_fault ($file, $fnsig, $line, #Fault, (Fault)__VA_OPT__ (, ) __VA_ARGS__);                           \
		(ark_expect_t (Ctx)) {                                                                                         \
			._fault = (Fault),                                                                                         \
		};                                                                                                             \
	})

#define ark_fault(Fault, ...)                                                                                          \
	({                                                                                                                 \
		ark_record_fault ($file, $fnsig, $line, #Fault, (Fault)__VA_OPT__ (, ) __VA_ARGS__);                           \
		Fault;                                                                                                         \
	})

#define ark_propagate_fault(...)                                                                                       \
	ark_pp_concat (__ark_propagate_fault_, ark_pp_nargs (__VA_ARGS__)) (ark_pp_unique_id (__f_), __VA_ARGS__)

#define __ark_propagate_fault_1(F, Call)                                                                               \
	do {                                                                                                               \
		fault F = Call;                                                                                                \
		ark_expect_on_fault (F) {                                                                                      \
			return F;                                                                                                  \
		}                                                                                                              \
	} while (0)

#define __ark_propagate_fault_2(F, Ctx, Call)                                                                          \
	do {                                                                                                               \
		fault F = Call;                                                                                                \
		ark_expect_on_fault (F) {                                                                                      \
			return (ark_expect_t (Ctx)) {                                                                              \
				._fault = F,                                                                                           \
			};                                                                                                         \
		}                                                                                                              \
	} while (0)

#define ark_propagate_unexpected(...)                                                                                  \
	ark_pp_concat (__ark_propagate_unexpected_, ark_pp_nargs (__VA_ARGS__)) (ark_pp_unique_id (__r_), __VA_ARGS__)

#define __ark_propagate_unexpected_1(R, Call)                                                                          \
	({                                                                                                                 \
		auto R = Call;                                                                                                 \
		ark_expect_on_fault (R._fault) {                                                                               \
			return R._fault;                                                                                           \
		}                                                                                                              \
		R.unwrap;                                                                                                      \
	})

#define __ark_propagate_unexpected_2(R, Ctx, Call)                                                                     \
	({                                                                                                                 \
		auto R = Call;                                                                                                 \
		ark_expect_on_fault (R._fault) {                                                                               \
			return (ark_expect_t (Ctx)) {._fault = R._fault};                                                          \
		}                                                                                                              \
		R.unwrap;                                                                                                      \
	})

#define $catch_fault(Fault, FaultObj)                                                                                  \
	ark_expect_on_fault ((Fault))                                                                                      \
		for (ark_internal_class (fault_calle_site_info) * (FaultObj) = ark_fault_record (), ** __once_ = &(FaultObj);  \
			 __once_;                                                                                                  \
			 __once_ = nullptr)

#define $catch(Call, FaultObj, ...) __ark_catch_ (ark_pp_unique_id (__r_), (Call), (FaultObj), __VA_ARGS__)
#define __ark_catch_(R, Call, FaultObj, ...)                                                                           \
	({                                                                                                                 \
		auto R = Call;                                                                                                 \
		$catch_fault (R._fault, FaultObj) {                                                                            \
			__VA_ARGS__                                                                                                \
		}                                                                                                              \
		R.unwrap;                                                                                                      \
	})

#define $catch_discard(Call, ...) __ark_catch_discard_ (ark_pp_unique_id (__r_), (Call), __VA_ARGS__)
#define __ark_catch_discard_(R, Call, ...)                                                                             \
	({                                                                                                                 \
		auto R = Call;                                                                                                 \
		ark_expect_on_fault (R._fault) __VA_ARGS__                                                                     \
		R.unwrap;                                                                                                      \
	})

ARKAPI __decl_overloadable__ __decl_cold__ __decl_noinline__ u0 ark_record_fault (
	CString __noalias__ file_,
	CString __noalias__ fnsig_,
	u32					line_,
	CString __noalias__ to_str_,
	fault				value_,
	CString __noalias__ fmt_,
	...
);

ARKAPI __decl_overloadable__ __decl_cold__ __decl_noinline__ u0 ark_record_fault (
	CString __noalias__ file_, CString __noalias__ fnsig_, u32 line_, CString __noalias__ to_str_, fault value_
);

ARKAPI __decl_cold__ __decl_noinline__ ark_internal_class (fault_calle_site_info) * ark_fault_record (u0);

ARK_END

#endif /* ARKLIB_INTERNALS_EXPECT_H_ */
