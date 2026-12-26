ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io) {
	PDBG_ENTER();

	auto state = ParserState_None;
	ParserStateIO state_io = {
		.src_pos = io->src_pos,
		.src = io->src,
		.symdb = io->symdb
	};

	ParserBranch branch = {};

	auto const res = ParserState_invoke(state, &branch, &state_io);

	PDBG_EXIT();
	return res;
}
