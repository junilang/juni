[[nodiscard]]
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

[[nodiscard]]
AlcRes ParserState_copy(
	ParserState this, Alc alc, ParserState *out_copy
) {
	auto const class = ParserState_class(this);
	auto const data = ParserState_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserStateClass_##N: \
				return ParserState_##N##_copy(data, alc, out_copy);

			XIFY(ParserState_XS)
		#undef X
	}
}

[[nodiscard]]
AlcRes ParserState_destroy(
	ParserState this, Alc alc
) {
	auto const class = ParserState_class(this);
	auto const data = ParserState_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserStateClass_##N: \
				return ParserState_##N##_destroy(data, alc);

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
