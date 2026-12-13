TEST(ZZ) {
	BumpAlc_LOCAL(alc, 4096);

	ParserState state;
	AlcRes_ASSERT(ParserState_Type_create(alc, &state));

	ParserRes_ASSERT(ParserState_invoke(ParserState_None, nullptr, nullptr, nullptr));
	ParserRes_ASSERT(ParserState_invoke(state, nullptr, nullptr, nullptr));

	PRINTA(ctx->log, "none: ", ParserState_asFmt(ParserState_None), "\n");
	PRINTA(ctx->log, "type: ", ParserState_asFmt(state), "\n");

	AlcRes_ASSERT(ParserState_destroy(state, alc));

	return 0;
}
