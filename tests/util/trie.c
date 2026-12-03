TEST(ZZ) {
	ubyte buffer[2048];
	BumpAlc bump_alc;
	BumpAlc_init(&bump_alc, buffer, sizeof(buffer));
	Alc alc = BumpAlc_asAlc(&bump_alc);

	Trie trie;

	trie = TrieRes_UNWRAP(
		Trie_create(alc, (Ptr)1, STR("hello_world"))
	);
	trie = TrieRes_UNWRAP(
		Trie_set(trie, alc, (Ptr)2, STR("hello_chuds"))
	);

	SinkRes_ASSERT(
		Trie_fmt(trie, 0, ctx->log)
	);

	return 0;
}
