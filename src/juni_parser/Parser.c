ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io) {
	PDBG_ENTER();

	auto state = ParserState_None;
	ParserStateIO state_io = {
		.src_pos = io->src_pos,
		.src = io->src,
		.symdb = io->symdb
	};

	ParserBranch branch = {};

	//auto const res = ParserState_invoke(state, ctx, &branch, &state_io);
	//if (res) return res;

	PDBG_EXIT();
	return ParserRes_Ok;
}
