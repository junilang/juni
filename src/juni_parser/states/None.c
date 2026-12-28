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

IFmt_GENERATE(ParserState_None, Ptr)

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
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
);

[[nodiscard]]
ParserRes ParserState_None_valuehandler(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io, ParserValue value
) {
	auto const vclass = ParserValue_class(value);

	PDBG_ENTER(ParserValueClass_str[vclass]);

	switch (vclass) {
		case ParserValueClass_Type: {
			auto const type = *(const Type*)ParserValue_value(value);

			PDBG_BEGIN();
			PDBG_(Type_asFmt(type));
			auto const extent = ParserValue_extent(value);
			if (extent) {
				PDBG_(" ",SourceExtent_asFmt(extent));
			}
			PDBG_END();

			PDBG_RETURN(
				ParserState_None_invoke(ParserState_None, ctx, io)
			);

			//PDBG_RETURN(ParserRes_Continue);
		}

		default:
	}

	PDBG_RETURN(ParserRes_Reject);
}

[[nodiscard]]
ParserRes ParserState_None_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
) {
	PDBG_ENTER(S(true), SourcePos_asFmt(&io->src_pos));

	auto const res = ParserState_branch(vthis, ctx, io, &ParserState_None_valuehandler);

	PDBG_RETURN(res);
}
