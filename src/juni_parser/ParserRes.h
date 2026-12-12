ENUM_GENERATE(ParserRes, u8,
	Ok,
	ErrUnknown,
	Aux
)

PANIC_RES_GENERATE(ParserRes, ParserRes_str)
ASSERT_RES_GENERATE(ParserRes)

#define ParserRes_PANIC(res) PANIC_RES(ParserRes, res)
#define ParserRes_ASSERT(res) ASSERT_RES(ParserRes, res)
