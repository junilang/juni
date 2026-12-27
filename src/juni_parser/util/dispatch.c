typedef struct {
	ParserState_ValueHandler handler;
	Trie symdb;
	usize offset;
	const ubyte *source_begin;
	const ubyte *source_end;
} ParserState_branch_State_;

ParserRes ParserState_branch_(
	Ptr state_data, ParserBranch *ctx, ParserStateIO *io,
	ParserState_branch_State_ *istate
) {
	auto offset = istate->offset;

	ParserSymbol sym;
	auto const sym_size = Parser_getsymbol(
		istate->source_begin + offset, istate->source_end, &istate->symdb, &sym
	);

	if (sym_size == 0)
		return ParserRes_Ok;

	offset += sym_size;
	istate->offset = offset;

	auto const res = ParserState_branch_(
		state_data, ctx, io, istate
	);
	switch (ParserRes_strip(res)) {
		default:
		case ParserRes_Accept:
			return res;

		case ParserRes_Reject:
		case ParserRes_Ok:
	}

	ParserValue_STRUCT(union {
		Type type;
	}, Extent) vdata = {
		.extent = {
			.pos = io->src_pos,
			.length = offset
		}
	};

	ParserValueInfo vinfo = FLAGS(ParserValueMembers, Extent);

	auto const sym_class = ParserSymbol_class(sym);
	switch (sym_class) {
		default:
			return ParserRes_Reject;

		case ParserSymbolClass_Type: {
			const ParserSymbol_Type *data = ParserSymbol_data(sym);
			vinfo |= FIELD(ParserValueClass, Type);
			vdata.value.type = data->type;
			break;
		}
	}

	auto const value = ParserValue_init(&vdata, vinfo);
	return istate->handler(state_data, ctx, io, value);
}


ParserRes ParserState_branch(
	Ptr state_data, ParserBranch *ctx, ParserStateIO *io, ParserState_ValueHandler handler
) {
	ParserState_branch_State_ istate = {
		.handler = handler,
		.symdb = io->symdb,
		.source_begin = Source_at(io->src, io->src_pos.offset),
		.source_end = Source_end(io->src),
		.offset = 0
	};

	return ParserState_branch_(state_data, ctx, io, &istate);
}
