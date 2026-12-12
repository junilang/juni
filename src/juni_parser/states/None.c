ParserRes ParserState_None_invoke(
	Ptr this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	PDBG_ENTER();

	PDBG("hello");

	PDBG_EXIT();
	return ParserRes_Ok;
}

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
