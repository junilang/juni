[[nodiscard]]
ParserRes ParserInline_whitespace(
	ParserState state, ParserBranch *ctx, ParserSubrIO *io, ParserState_ValueHandler handler
) {
	PDBG("whitespace@",SourcePos_asFmt(&io->src_pos));

	auto const src = io->src;
	auto const src_pos = io->src_pos;
	auto const src_begin = Source_at(src, src_pos.offset);
	auto const src_end = Source_end(src);

	auto src_it = src_begin;
	for (; src_it < src_end; src_it++) {
		auto const c = *src_it;
		switch (c) {
			case 9: // HTAB
			//case 10: // LF
			case 13: // CR
			case 32: // SPC
				continue;

			default:
		}
		break;
	}

	auto const length = (usize)(src_it - src_begin);

	ParserStateIO state_io = {
		.src = src,
		.src_pos = SourcePos_advance(src_pos, src_begin, src_begin + length),
		.symdb = io->symdb
	};

	PDBG_RETURN(ParserState_invoke(state, ctx, &state_io));
}
