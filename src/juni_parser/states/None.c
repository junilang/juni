#if ParserState_PTRTAG
	constexpr ParserState ParserState_None = {
		.raw_value = CONSTEXPR_ptrtag(0, ParserStateClass_None)
	};

#else
	struct {
		ParserState_HEADER
	} const ParserState_None_;

	ParserState const ParserState_None = {
		.value = &ParserState_None_
	};
#endif

[[nodiscard]]
SinkRes ParserState_None_fmt(Ptr this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_None");
}

IFmt_GENERATE(ParserState_None, Ptr)

[[nodiscard]]
AlcRes ParserState_None_copy(
	Ptr this, Alc alc, ParserState *out_copy
) {
	*out_copy = ParserState_None;
	return AlcRes_Ok;
}

[[nodiscard]]
AlcRes ParserState_None_destroy(
	Ptr this, Alc alc
) {
	return AlcRes_Ok;
}

[[nodiscard]]
ParserRes ParserState_None_valuehandler(
	Ptr vthis, ParserBranch *branch, ParserStateIO *io, ParserValue value
) {
	auto const class = ParserValue_class(value);

	PDBG_ENTER(ParserValueClass_str[class]);

	PDBG_EXIT()
	return ParserRes_Ok;
}

[[nodiscard]]
ParserRes ParserState_None_invoke(
	Ptr this, ParserBranch *ctx, ParserStateIO *io
) {
	PDBG_ENTER();

	auto const res = ParserState_branch(this, ctx, io, &ParserState_None_valuehandler);

	PDBG_EXIT();
	return res;
}
