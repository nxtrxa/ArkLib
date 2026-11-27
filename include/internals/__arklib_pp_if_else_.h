#ifndef ARKLIB_INTERNALS_PP_IF_ELSE_H_
#define ARKLIB_INTERNALS_PP_IF_ELSE_H_

#define __IF_ELSE_1(TrueBranch_, FalseBranch_) TrueBranch_
#define __IF_ELSE_0(TrueBranch_, FalseBranch_) FalseBranch_

#define __IF_1(...) __VA_ARGS__
#define __IF_0(...)

#endif /* ARKLIB_INTERNALS_PP_IF_ELSE_H_ */
