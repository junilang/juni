#if ParserState_PTRTAG
	constexpr ParserState ParserState_None = {
		.raw_value = CONSTEXPR_ptrtag(0, ParserStateClass_None)
	};

#else
	struct {
		ParserState_HEADER
	} const ParserState_None_;

	ParserState const ParserState_None = {
		.value = &ParserState_None_
	};
#endif

[[nodiscard]]
SinkRes ParserState_None_fmt(Ptr this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_None");
}

IFmt_GENERATE(ParserState_None, Ptr);

[[nodiscard]]
AlcRes ParserState_None_copy(
	Ptr this, Alc alc, ParserState *out_copy
) {
	*out_copy = ParserState_None;
	return AlcRes_Ok;
}

[[nodiscard]]
AlcRes ParserState_None_destroy(
	Ptr this, Alc alc
) {
	return AlcRes_Ok;
}

[[nodiscard]]
ParserRes ParserState_None_invoke(
	Ptr this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	auto src_pos = io->src_pos;

	PDBG_ENTER(src_pos.offset);

	auto const src = io->src;
	auto src_it = Source_at(src, src_pos.offset);
	auto const src_end = Source_end(src);

	auto sym = ParserSymbol_Null;
	auto symdb_head = io->symdb;

	usize sym_size;
	while ((sym_size = Parser_getsymbol(src_it, src_end, &symdb_head, &sym))) {
		PDBG("symbol[",sym_size,"]: ", ParserSymbol_asFmt(sym));

		auto const sym_end = src_it + sym_size;
		auto const next_pos = SourcePos_advance(src_pos, src_it, sym_end);

		auto const sym_class = ParserSymbol_class(sym);
		switch (sym_class) {
			case ParserSymbolClass_Token: {
				break;
			}

			case ParserSymbolClass_Type: {
				const ParserSymbol_Type *data = ParserSymbol_data(sym);

				ParserStateIO state_io = {
					.src_pos = next_pos,
					.src = io->src,
					.symdb = io->symdb,
				};

				ParserState_Type state = {
					.type = Type_const(data->type)
				};

				ParserRes_FWD(ParserState_Type_invoke(
					&state, ctx, branch, &state_io
				));
				break;
			}

			default:;
		}

		src_it = sym_end;
	}

	PDBG_EXIT();
	return ParserRes_Ok;
}
