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
ParserRes ParserState_None_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
);

[[nodiscard]]
ParserRes ParserState_None_valuehandler(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io, ParserValue value
) {
	auto const vclass = ParserValue_class(value);
	auto const extent = ParserValue_extent(value);

	PDBG_BEGIN("handle ",ParserValueClass_str[vclass]);
	if (extent)
		PDBG_("@",SourceExtent_asFmt(extent));
	PDBG_(" ");

	switch (vclass) {
		case ParserValueClass_Type: {
			auto const type = *(const Type*)ParserValue_value(value);

			PDBG_END(Type_asFmt(type));

			Rc rc;
			if (!ParserValue_rc(value, &rc))
				rc = ConstRc;

			ParserState_Type state = {
				.type = type,
				.type_rc = rc
			};

			PDBG_RETURN(
				ParserState_Type_invoke(
					ParserState_init(&state, ParserStateClass_Type),
					ctx, io
				)
			);
		}

		default:
			PDBG_END("??");
	}

	PDBG_RETURN(ParserRes_Reject);
}

[[nodiscard]]
ParserRes ParserState_None_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
) {
	PDBG_ENTER();
	auto const res =  ParserState_branch(vthis, ctx, io, &ParserState_None_valuehandler);
	PDBG_RETURN(res);
}
