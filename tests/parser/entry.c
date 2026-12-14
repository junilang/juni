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

	auto const source_begin = Source_at(source_data, 0);
	auto const source_end = Source_end(source_data);

	usize const source_size = (usize)(source_end - source_begin);

	ParserContext pctx = {
		.log = ctx->log,
		.alc = alc
	};

	auto symdb = Trie_null;
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, (Ptr)1, STR("int")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, (Ptr)2, STR("int64")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, (Ptr)3, STR("float")));
	symdb = TrieRes_UNWRAP(Trie_set(symdb, alc, (Ptr)4, STR("float64")));

	SinkRes_ASSERT(Trie_fmt(symdb, 0, ctx->log));

	ParserSubrIO pio = {
		.src = source_data,
		.pos = SourcePos_zero,
		.symdb = symdb
	};

	auto const res = Parser_entry(&pctx, &pio);
	ParserRes_ASSERT(res);

	SourceRef_release(source);

	AlcRes_ASSERT(Alc_delete(OsAlc, buf));

	return 0;
}
