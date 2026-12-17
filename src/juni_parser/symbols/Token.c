constexpr ParserSymbolInfo ParserSymbol_Token_info =
	FIELD(ParserSymbolClass, Token)
;

#if ParserSymbol_PTRTAG
	typedef void ParserSymbol_Token;

	ParserToken ParserSymbol_Token_value(const ParserSymbol_Token *this) {
		return (ParserToken)(usize)this;
	}

	#define X(N) \
		constexpr ParserSymbol ParserSymbol_Token_##N = { \
			.raw_value = CONSTEXPR_ptrtag(ParserToken_##N, ParserSymbol_Token_info) \
		};

		XIFY(ParserToken_XS)
	#undef X

#else
	#error "TODO"

#endif

[[nodiscard]]
SinkRes ParserSymbol_Token_fmt(const ParserSymbol_Token *this, FmtSpec spec, Sink sink) {
	auto const token = ParserSymbol_Token_value(this);
	return PRINT(sink, "ParserSymbol_Token(",ParserToken_str[token],")");
}

IFmt_GENERATE(ParserSymbol_Token, const ParserSymbol_Token*);

[[nodiscard]]
AlcRes ParserSymbol_Token_destroy(Ptr this, Alc alc) {
	return AlcRes_Ok;
}
