constexpr ParserSymbolInfo ParserSymbol_Null_info =
	FIELD(ParserSymbolClass, Null)
;

#if ParserSymbol_PTRTAG
	constexpr ParserSymbol ParserSymbol_Null = {
		.raw_value = CONSTEXPR_ptrtag(0, ParserSymbol_Null_info)
	};

#else
	ParserSymbol_Generic_ const ParserSymbol_Null_ = {
		.next__ = (ParserSymbol){ .value = &ParserSymbol_Null_ },
		.info__ = ParserSymbol_nullinfo_
	};

	ParserSymbol const ParserSymbol_Null = { .value = &ParserSymbol_Null_ };

#endif

[[nodiscard]]
SinkRes ParserSymbol_Null_fmt(Ptr this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserSymbol_Null");
}

IFmt_GENERATE(ParserSymbol_Null, Ptr);

[[nodiscard]]
AlcRes ParserSymbol_Null_destroy(Ptr this, Alc alc) {
	return AlcRes_Ok;
}

bool ParserSymbol_isnull(ParserSymbol this) {
	return ParserSymbol_class(this) == ParserSymbolClass_Null;
}
