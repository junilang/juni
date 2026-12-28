typedef ParserRes (*ParserInline)(
	ParserState state, ParserBranch *ctx, ParserSubrIO *io, ParserState_ValueHandler handler
);
