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

ParserRes ParserState_None_invoke(
	Ptr this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	PDBG_ENTER();

	PDBG("hello");

	PDBG_EXIT();
	return ParserRes_Ok;
}

AlcRes ParserState_None_copy(
	Ptr this, Alc alc, ParserState *out_copy
) {
	*out_copy = ParserState_None;
	return AlcRes_Ok;
}

AlcRes ParserState_None_destroy(
	Ptr this, Alc alc
) {
	return AlcRes_Ok;
}

SinkRes ParserState_None_fmt(Ptr this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_None");
}

IFmt_GENERATE(ParserState_None, Ptr)
