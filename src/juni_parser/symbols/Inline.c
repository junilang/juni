#if ParserSymbol_PTRTAG
	[[nodiscard]]
	SinkRes ParserSymbol_Inline_fmt(ConstPtr vthis, FmtSpec spec, Sink sink) {
		return PRINT(sink, "ParserSymbol_Inline(",vthis,")");
	}

	IFmt_GENERATE(ParserSymbol_Inline, ConstPtr);

	[[nodiscard]]
	AlcRes ParserSymbol_Inline_destroy(Ptr this, Alc alc) {
		return AlcRes_Ok;
	}

	[[nodiscard]]
	AlcRes ParserSymbol_Inline_create(Alc alc, ParserInline Inline, ParserSymbol *out_this) {
		*out_this = ParserSymbol_init((Ptr)Inline, FIELD(ParserSymbolClass, Inline));
		return AlcRes_Ok;
	}

	ParserInline ParserSymbol_Inline_value(ConstPtr vthis) {
		return (ParserInline)vthis;
	}

#else
	#error "TODO"

#endif
