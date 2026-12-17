usize Parser_getsymbol(
	const ubyte *const source, const ubyte *const source_end,
	Trie *io_symdb, ParserSymbol *out_symbol
) {
	Trie head = *io_symdb;

	if (Trie_isnull(head))
		goto no_match;

	auto it = source;

	while (true) {
		if (it >= source_end) goto no_match;

		if (Trie_isbranch(head)) {
			const TrieBranch *data = Trie_data(head);
			head = TrieBranch_next(data, *it);
			it++;
		} else {
			const TrieSegment *data = Trie_data(head);

			if (it >= source_end) goto no_match;

			auto const src_size = (usize)(it - source_end);
			auto cmp_size = data->size;
			if (src_size < cmp_size)
				cmp_size = (TrieSize)src_size;

			if (memcmp(it, data->data, cmp_size) != 0)
				goto no_match;

			head = data->next;
			it += cmp_size;
		}

		if (Trie_isnull(head))
			goto no_match;

		if (Trie_isoccupied(head)) {
			*io_symdb = head;
			out_symbol->value = Trie_value(head);
			return (usize)(it - source);
		}
	}

	no_match:
	return 0;
}
