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
	#define X(C, N) ParserDiag_##N,
		#include "diag_messages.inc"
	#undef X
	ParserDiag_size
} ParserDiag;

const String ParserDiag_str[] = {
	#define X(C, N) [ParserDiag_##N] = String_INIT(#N),
		#include "diag_messages.inc"
	#undef X
};

const String ParserDiag_code[] = {
	#define X(C, N) [ParserDiag_##N] = String_INIT(#C),
		#include "diag_messages.inc"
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

} ParserLogEntry;
