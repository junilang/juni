typedef struct {
	ParserState_HEADER
} ParserState_Type;

ParserRes ParserState_Type_invoke(
	ParserState_Type *this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	PDBG_ENTER();

	PDBG_EXIT();
	return ParserRes_Ok;
}

AlcRes ParserState_Type_copy(
	Ptr this, Alc alc, ParserState *out_copy
) {
	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(ParserState_Type), _Alignof(ParserState_Type), BUILD_SAFE)
	, nullptr, nullptr);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	auto const copy = (ParserState_Type*)ptr;

	*out_copy = ParserState_init(copy, ParserStateClass_Type);
	return AlcRes_Ok;
}

AlcRes ParserState_Type_destroy(
	ParserState_Type *this, Alc alc
) {
	return Alc_delete(alc, this);
}

SinkRes ParserState_Type_fmt(Ptr this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_Type");
}

IFmt_GENERATE(ParserState_Type, ParserState_Type*)

[[nodiscard]]
AlcRes ParserState_Type_create(Alc alc, ParserState *out_state) {
	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(ParserState_Type), _Alignof(ParserState_Type), BUILD_SAFE)
	, nullptr, nullptr);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	auto const this = (ParserState_Type*)ptr;

	*out_state = ParserState_init(this, ParserStateClass_Type);
	return AlcRes_Ok;
}
