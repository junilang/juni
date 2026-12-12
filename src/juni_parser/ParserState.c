ParserRes ParserState_invoke(
	ParserState this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	auto const class = ParserState_class(this);
	auto const data = ParserState_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserStateClass_##N: \
				return ParserState_##N##_invoke(data, ctx, branch, io);

			XIFY(ParserState_XS)
		#undef X
	}
}
