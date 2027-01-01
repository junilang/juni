ENUM_GENERATE(ParserDiagClass, u8,
	None,
	Info,
	Note,
	Suggest,
	Warn,
	Error,
	Panic
);

typedef enum : u16 {
	#define X(C, N, ...) ParserDiag_##N,
		#include "diag/def.inc"
	#undef X
	ParserDiag_size
} ParserDiag;

const String ParserDiag_str[] = {
	#define X(C, N, ...) [ParserDiag_##N] = String_INIT(#N),
		#include "diag/def.inc"
	#undef X
};

const String ParserDiag_code[] = {
	#define X(C, N, ...) [ParserDiag_##N] = String_INIT(#C),
		#include "diag/def.inc"
	#undef X
};

ParserDiagClass ParserDiag_class(ParserDiag diag) {
	switch (diag) {
		case ParserDiag_Info_BEGIN ... ParserDiag_Info_END:
			return ParserDiagClass_Info;
		case ParserDiag_Note_BEGIN ... ParserDiag_Note_END:
			return ParserDiagClass_Note;
		case ParserDiag_Suggest_BEGIN ... ParserDiag_Suggest_END:
			return ParserDiagClass_Suggest;
		case ParserDiag_Warn_BEGIN ... ParserDiag_Warn_END:
			return ParserDiagClass_Warn;
		case ParserDiag_Error_BEGIN ... ParserDiag_Error_END:
			return ParserDiagClass_Error;
		case ParserDiag_Panic_BEGIN ... ParserDiag_Panic_END:
			return ParserDiagClass_Panic;
		default:
	}
	return ParserDiagClass_None;
}

typedef struct {

} ParserDiagObject;

#define XARG(A) ParserDiagObject A;
#define XARG5(...) _Pragma("GCC error \"too many diagnostic arguments\"")
#define XARG4(A, ...) XARG(A) __VA_OPT__(XARG5(__VA_ARGS__))
#define XARG3(A, ...) XARG(A) __VA_OPT__(XARG4(__VA_ARGS__))
#define XARG2(A, ...) XARG(A) __VA_OPT__(XARG3(__VA_ARGS__))
#define XARG1(A, ...) XARG(A) __VA_OPT__(XARG2(__VA_ARGS__))

#define X(C, N, ...) \
	__VA_OPT__( \
	typedef struct { \
		XARG1(__VA_ARGS__) \
	} ParserDiag_##N##_Args; \
	)

	#include "diag/def.inc"
#undef X

#define LOCALIZE_ParserDiag true
#define XV_(E,M) E##_##M
#define XV(E,M) XV_(E,M)
#define X(E, ...) __VA_ARGS__

X(Test, "hello", XV(msg))

#undef X

#undef LOCALIZE_ParserDiag

typedef struct {

} ParserLogEntry;
