[[nodiscard]]
ParserRes ParserState_invoke(
	ParserState this, ParserBranch *branch, ParserStateIO *io
) {
	auto const class = ParserState_class(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserStateClass_##N: \
				return ParserState_##N##_invoke(this, branch, io);

			XIFY(ParserState_XS)
		#undef X
	}
}

Fmt ParserState_asFmt(ParserState this) {
	auto const class = ParserState_class(this);
	auto const data = ParserState_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserStateClass_##N: \
				return ParserState_##N##_asFmt(data);

			XIFY(ParserState_XS)
		#undef X
	}
}
