Fmt ParserSymbol_asFmt(ParserSymbol this) {
	auto const class = ParserSymbol_class(this);
	auto const data = ParserSymbol_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserSymbolClass_##N: \
				return ParserSymbol_##N##_asFmt(data);

			XIFY(ParserSymbol_XS)
		#undef X
	}
}

AlcRes ParserSymbol_destroy(ParserSymbol this, Alc alc) {
	auto const class = ParserSymbol_class(this);
	auto const data = ParserSymbol_data(this);

	switch (class) {
		default:
			UNREACHABLE(BUILD_SAFE);

		#define X(N) \
			case ParserSymbolClass_##N: \
				return ParserSymbol_##N##_destroy(data, alc);

			XIFY(ParserSymbol_XS)
		#undef X
	}
}
