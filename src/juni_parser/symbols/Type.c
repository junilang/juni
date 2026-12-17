typedef struct {
	ParserSymbol_HEADER
	Type type;
} ParserSymbol_Type;

[[nodiscard]]
SinkRes ParserSymbol_Type_fmt(const ParserSymbol_Type *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserSymbol_Type(",Type_asFmt(this->type),")");
}

IFmt_GENERATE(ParserSymbol_Type, const ParserSymbol_Type*);

[[nodiscard]]
AlcRes ParserSymbol_Type_destroy(ParserSymbol_Type *this, Alc alc) {
	AlcRes_FWD(Type_destroy(this->type, alc));
	return Alc_delete(alc, this);
}

[[nodiscard]]
AlcRes ParserSymbol_Type_create(Alc alc, Type type, ParserSymbol *out_symbol) {
	ParserSymbol_Type *this = AlcPtr_FWDRES(Alc_NEW(alc, ParserSymbol_Type));
	AlcRes_FWD(Type_copy(type, alc, &this->type));

	*out_symbol = ParserSymbol_init(this, FIELD(ParserSymbolClass, Type));
	return AlcRes_Ok;
}
