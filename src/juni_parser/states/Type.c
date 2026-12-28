typedef struct {
	ParserState_HEADER
	Type type;
} ParserState_Type;

[[nodiscard]]
SinkRes ParserState_Type_fmt(ParserState_Type *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_Type(",Type_asFmt(this->type),")");
}

IFmt_GENERATE(ParserState_Type, ParserState_Type*);

[[nodiscard]]
AlcRes ParserState_Type_copy(
	ParserState_Type *this, Alc alc, ParserState *out_copy
) {
	ParserState_Type *copy = AlcPtr_FWDRES(Alc_NEW(alc, ParserState_Type));
	AlcRes_FWD(Type_copy(this->type, alc, &copy->type));

	*out_copy = ParserState_init(copy, ParserStateClass_Type);
	return AlcRes_Ok;
}

[[nodiscard]]
AlcRes ParserState_Type_destroy(
	ParserState_Type *this, Alc alc
) {
	return Alc_delete(alc, this);
}

[[nodiscard]]
AlcRes ParserState_Type_create(Alc alc, Type type, ParserState *out_state) {
	ParserState_Type *this = AlcPtr_FWDRES(Alc_NEW(alc, ParserState_Type));
	AlcRes_FWD(Type_copy(type, alc, &this->type));

	*out_state = ParserState_init(this, ParserStateClass_Type);
	return AlcRes_Ok;
}

[[nodiscard]]
ParserRes ParserState_Type_invoke(
	ParserState vthis, ParserBranch *branch, ParserStateIO *io
) {
	const ParserState_Type *this = ParserState_data(vthis);
	PDBG_ENTER(Type_asFmt(this->type));

	PDBG_EXIT();
	return ParserRes_Ok;
}
