TEST(ZZ) {
	usize buffer_size = 1024 * 1024 * 64; // 128MB

	ubyte *buffer = AlcPtr_UNWRAP(
		Alc_invoke(OsAlc,
			AlcReq_new(buffer_size, 0, true)
		, &buffer_size, nullptr)
	);

	BumpAlc bump_alc;
	BumpAlc_init(&bump_alc, buffer, buffer_size);
	Alc alc = BumpAlc_asAlc(&bump_alc);

	FsFile file;
	FsRes_ASSERT(
		FsFile_open(
			String_FROM("tests/util/words_alpha.txt"),
			FsFileMode_Read,
			&file
		)
	);

	FsMapping mapping;
	FsRes_ASSERT(
		FsFile_map(file, FsMappingMode_Read, &mapping)
	);

	const u8 *it = FsMapping_data(&mapping);
	auto const end = it + FsMapping_size(&mapping);

	auto trie = Trie_null;

	const u8 *segment = it;
	constexpr auto maxcount = usize_max;
	usize count = 0;
	for (; it < end; it++) {
		if (*it == 10) {
			auto const segment_size = (usize)(it - segment);
			ASSERT(segment_size <= TrieSize_max);

			auto const res = Trie_set(
				trie, alc, (Ptr)count, segment, (TrieSize)segment_size
			);

			if (TrieRes_getres(res)) break;

			trie = TrieRes_getvalue(res);

			count++;
			if (count > maxcount) break;

			segment = ++it;
		}
	}

	SinkRes_ASSERT(
		Trie_fmt(trie, 0, ctx->log)
	);

	PRINTA(ctx->log, "\nCount: ",count,"\n");

	FsRes_ASSERT(FsMapping_unmap(&mapping));
	FsRes_ASSERT(FsFile_close(file));

	return 0;
}
