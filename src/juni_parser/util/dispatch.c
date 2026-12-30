typedef struct {
	ParserState_ValueHandler handler;
	Trie symdb;
	usize offset;
	const ubyte *src_begin;
	const ubyte *src_end;
} ParserState_branch_State_;

ParserRes ParserState_branch_(
	ParserState state, ParserBranch *ctx, ParserStateIO *io,
	ParserState_branch_State_ *istate
) {
	auto const src_begin = istate->src_begin;
	auto offset = istate->offset;

	ParserSymbol sym;
	auto const sym_size = Parser_getsymbol(
		src_begin + offset, istate->src_end, &istate->symdb, &sym
	);

	if (sym_size == 0)
		return ParserRes_Ok;

	offset += sym_size;
	istate->offset = offset;

	auto res = ParserState_branch_(
		state, ctx, io, istate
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
		ParserInline inline_;
		ParserSubr subr;
	}, Extent) vdata = {
		.extent = {
			.pos = io->src_pos,
			.length = offset
		}
	};

	ParserValueInfo vinfo = FLAGS(ParserValueMembers, Extent);

	bool is_subr = false;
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

		case ParserSymbolClass_Inline: {
			auto const data = ParserSymbol_data(sym);
			vinfo |= FIELD(ParserValueClass, Inline);
			vdata.value.inline_ = ParserSymbol_Inline_value(data);
			is_subr = true;
			break;
		}

		case ParserSymbolClass_Subr: {
			auto const data = ParserSymbol_data(sym);
			vinfo |= FIELD(ParserValueClass, Subr);
			vdata.value.subr = ParserSymbol_Subr_value(data);
			is_subr = true;
			break;
		}
	}

	auto const value = ParserValue_init(&vdata, vinfo);

	union {
		ParserCommonIO common;
		ParserStateIO state;
		ParserSubrIO subr;
	} next_io = {
		.common = {
			.symdb = io->symdb,
			.src_pos = SourcePos_advance(io->src_pos, src_begin, src_begin + offset),
			.src = io->src
		}
	};

	auto const handler = istate->handler;
	res = handler(state, ctx, &next_io.state, value);
	switch (ParserRes_strip(res)) {
		default:
		case ParserRes_Accept:
			return res;

		case ParserRes_Reject:
		case ParserRes_Ok:
	}

	if (!is_subr) return res;

	next_io.subr.invoke_offset = offset;
	next_io.subr.invoke_sym = sym;
	next_io.subr.src_pos = io->src_pos;

	switch (sym_class) {
		case ParserSymbolClass_Inline:
			return vdata.value.inline_(state, ctx, &next_io.subr, handler);

		case ParserSymbolClass_Subr:

		default:
			UNREACHABLE(BUILD_SAFE);
	}
}


ParserRes ParserState_branch(
	ParserState state, ParserBranch *ctx, ParserStateIO *io, ParserState_ValueHandler handler
) {
	PDBG_ENTER(ParserState_asFmt(state));

	ParserState_branch_State_ istate = {
		.handler = handler,
		.symdb = io->symdb,
		.src_begin = Source_at(io->src, io->src_pos.offset),
		.src_end = Source_end(io->src),
		.offset = 0
	};

	auto const res = ParserState_branch_(state, ctx, io, &istate);
	switch (ParserRes_strip(res)) {
		case ParserRes_Reject:
		case ParserRes_Accept:
			PDBG_RETURN(ParserRes_Ok);

		default:
	}

	PDBG_RETURN(res);
}
