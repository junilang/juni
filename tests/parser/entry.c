


TEST(ZZ) {
	usize buf_size = 1024 * 1024 * 16; // 16MB
	ubyte *const buf = AlcPtr_UNWRAP(
		Alc_invoke(OsAlc, AlcReq_new(buf_size, _Alignof(usize), true), &buf_size, nullptr)
	);

	BumpAlc bump_alc; BumpAlc_init(&bump_alc, buf, buf_size);
	Alc alc = BumpAlc_asAlc(&bump_alc);

	FsFile source_file;
	FsRes_ASSERT(
		FsFile_open(String_FROM("tests/parser/sample.juni"), FsFileMode_Read, &source_file)
	);

	FsMapping source_mapping;
	FsRes_ASSERT(
		FsFile_map(&source_file, FsMappingMode_Read, &source_mapping)
	);

	SourceRef source;

	AlcRes_ASSERT(
		Source_create(alc, STR("<sample>"),
			FsMapping_data(&source_mapping),
			FsMapping_size(&source_mapping),
			&source
		)
	);

	FsRes_ASSERT(FsMapping_unmap(&source_mapping));
	FsRes_ASSERT(FsFile_close(&source_file));


	auto const source_data = SourceRef_data(source);

	ParserContext pctx = {
		.log = ctx->log,
		.alc = alc
	};

	ParserSymbol sym_const; AlcRes_ASSERT(
		ParserSymbol_Type_create(alc,
			PrimitiveType_asType(PrimitiveType_Const),
			&sym_const
		)
	);

	ParserSymbol sym_qual1; AlcRes_ASSERT(
		ParserSymbol_Type_create(alc,
			PrimitiveType_asType(PrimitiveType_TestQual1),
			&sym_qual1
		)
	);

	ParserSymbol sym_qual2; AlcRes_ASSERT(
		ParserSymbol_Type_create(alc,
			PrimitiveType_asType(PrimitiveType_TestQual2),
			&sym_qual2
		)
	);

	ParserSymbol sym_qual3; AlcRes_ASSERT(
		ParserSymbol_Type_create(alc,
			PrimitiveType_asType(PrimitiveType_TestQual3),
			&sym_qual3
		)
	);

	ParserSymbol sym_int; AlcRes_ASSERT(
		ParserSymbol_Type_create(alc,
			PrimitiveType_asType(PrimitiveType_Int),
			&sym_int
		)
	);

	ParserSymbol sym_whitespace; AlcRes_ASSERT(
		ParserSymbol_Inline_create(alc,
			&ParserInline_whitespace,
			&sym_whitespace
		)
	);


	auto symdb = Trie_null;
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_const.value, STR("const")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_qual1.value, STR("qual1")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_qual2.value, STR("qual2")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_qual3.value, STR("qual3")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_int.value, STR("int")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, sym_whitespace.value, STR(" ")));

	/*
	PRINTA(ctx->log, "const: ", ParserSymbol_asFmt(sym_const), "\n");
	PRINTA(ctx->log, "int: ", ParserSymbol_asFmt(sym_int), "\n");
	PRINTA(ctx->log, "whitespace: ", ParserSymbol_asFmt(sym_whitespace), "\n");

	SinkRes_ASSERT(Trie_fmt(symdb, 0, ctx->log));
	*/

	ParserSubrIO pio = {
		.src_pos = SourcePos_zero,
		.src = source_data,
		.symdb = symdb
	};

	auto const res = Parser_entry(&pctx, &pio);
	if (ParserRes_isbad(res)) {
		ParserRes_ASSERT(res);
	}

	SourceRef_release(source);

	AlcRes_ASSERT(Alc_delete(OsAlc, buf));

	return 0;
}
