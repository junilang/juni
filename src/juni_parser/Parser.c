ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io) {
	PDBG_ENTER();

	auto const src = io->src;
	auto const symdb = io->symdb;

	if (Trie_isnull(symdb))
		goto end_search;

	auto const end = Source_end(src);
	auto const name = Source_name(src);

	auto pos = io->pos;
	auto begin = Source_at(src, pos.offset);
	auto it = begin;
	auto head = symdb;

	next:;
	if (Trie_isnull(head)) {
		pos = SourcePos_advance(pos, begin, it);
		begin = it;
		head = symdb;
	}

	if (Trie_isoccupied(head)) {
		auto const id = String_create(begin, (usize)(it - begin));
		PDBG(name,":",pos.row,":",pos.col," \"",id,"\" = ",Trie_value(head));
	}

	if (Trie_isbranch(head))
		goto branch;

	{
		const TrieSegment *data = Trie_data(head);

		if (it >= end) goto end_search;

		auto const src_size = (usize)(it - end);
		auto cmp_size = data->size;
		if (src_size < cmp_size)
			cmp_size = (TrieSize)src_size;

		if (memcmp(it, data->data, cmp_size) != 0) {
			head = Trie_null;
			goto next;
		}

		it += cmp_size;

		head = data->next;
		goto next;
	}

	branch: {
		const TrieBranch *data = Trie_data(head);
		if (it >= end) goto end_search;

		head = TrieBranch_next(data, it[0]);
		it++;

		goto next;
	}

	end_search:;
	PDBG_EXIT();
	return ParserRes_Ok;
}
