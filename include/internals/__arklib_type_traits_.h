#ifndef ARK_INTERNALS_TYPE_TRAITS_H_
#define ARK_INTERNALS_TYPE_TRAITS_H_

#import "__arklib_features_.h"

ARK_BEGIN

/* Type Class Identifiers matching __builtin_classify_type */
enum {
	ARK_INTEGER_TYPE_CLASS = 1,
#define $integer_type ARK_INTEGER_TYPE_CLASS

	ARK_ENUM_TYPE_CLASS = 3,
#define $enum_type ARK_ENUM_TYPE_CLASS

	ARK_BOOL_TYPE_CLASS = 4,
#define $bool_type ARK_BOOL_TYPE_CLASS

	ARK_POINTER_TYPE_CLASS = 5,
#define $pointer_type ARK_POINTER_TYPE_CLASS

	ARK_REAL_TYPE_CLASS = 8,
#define $float_type ARK_REAL_TYPE_CLASS

	ARK_COMPLEX_TYPE_CLASS = 9,
#define $complex_type ARK_COMPLEX_TYPE_CLASS

	ARK_STRUCT_TYPE_CLASS = 12,
#define $struct_type ARK_STRUCT_TYPE_CLASS

	ARK_UNION_TYPE_CLASS = 13,
#define $union_type ARK_UNION_TYPE_CLASS

	ARK_BITINT_TYPE_CLASS = 18,
#define $bitint_type ARK_BITINT_TYPE_CLASS

	ARK_VECTOR_TYPE_CLASS = 19,
#define $vector_type ARK_VECTOR_TYPE_CLASS
};

/* Trait Evaluation Predicates */
#define $typeswitch		   _Generic
#define $typematch(T_, U_) ARK_TYPES_COMPATIBLE_P (typeof_unqual (T_), typeof_unqual (U_))
#define $typeclass(Type_)  ARK_CLASSIFY_TYPE (Type_)

#define $is_bool(Expr)				($typeclass (Expr) == $bool_type)
#define $is_primitive_integer(Expr) ($typeclass (Expr) == $integer_type)
#define $is_float(Expr)				($typeclass (Expr) == $float_type)
#define $is_complex(Expr)			($typeclass (Expr) == $complex_type)
#define $is_bitint(Expr)			($typeclass (Expr) == $bitint_type)
#define $is_pointer(Expr)			($typeclass (Expr) == $pointer_type)
#define $is_enum(Expr)				($typeclass (Expr) == $enum_type)
#define $is_union(Expr)				($typeclass (Expr) == $union_type)
#define $is_struct(Expr)			($typeclass (Expr) == $struct_type)
#define $is_vector(Expr)			($typeclass (Expr) == $vector_type)

#define $is_integer(Expr)  ($is_primitive_integer (Expr) || $is_bitint (Expr))
#define $is_real(Expr)	   ($is_float (Expr) || $is_integer (Expr))
#define $is_integral(Expr) ($is_integer (Expr) || $is_bool (Expr))

#define $is_c_array(Expr)	(ARK_IS_C_ARRAY (Expr))
#define $is_constexpr(Expr) (ARK_CONSTANT_P (Expr))

/* Structural & Nominal Construction Templates */

#define ark_internal_symbol(Sym)  ark_pp_concat (__ark_internal_, Sym, _)
#define ark_internal_class(Class) ark_pp_concat (__ark_internal_class_, Class, _)

#define ARK_CLASS(Name, ...)                                                                                           \
	typedef struct ark_pp_concat (class_, Name) * ark_pp_concat (Name, _p);                                            \
	typedef struct ark_pp_concat (class_, Name) Name;                                                                  \
	struct __VA_ARGS__ ark_pp_concat (class_, Name)

#define ARK_INTERNAL_CLASS(Name, ...)                                                                                  \
	typedef struct ark_internal_class (Name) * ark_pp_concat (ark_internal_class (Name), p);                           \
	typedef struct ark_internal_class (Name) ark_internal_class (Name);                                                \
	struct __VA_ARGS__ ark_internal_class (Name)

#define ARK_INTERFACE(Name, ...)                                                                                       \
	typedef struct ark_pp_concat (interface_, Name) Name;                                                              \
	struct __VA_ARGS__ ark_pp_concat (interface_, Name)

#define ARK_ENUM(Name, ...)                                                                                            \
	ARKLIB_PRAGMA_PUSH                                                                                                 \
	ARKLIB_PRAGMA_IGNORE ("-Wpedantic")                                                                                \
	typedef enum ark_pp_concat (enum_, Name) Name;                                                                     \
	ARKLIB_PRAGMA_POP                                                                                                  \
	enum __VA_ARGS__ ark_pp_concat (enum_, Name)

#define ARK_UNION(Name, ...)                                                                                           \
	typedef union ark_pp_concat (union_, Name) Name;                                                                   \
	union __VA_ARGS__ ark_pp_concat (union_, Name)

ARK_END

#endif /* ARK_INTERNALS_TYPE_TRAITS_H_ */
