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
ParserRes ParserState_None_valuehandler(
	Ptr vthis, ParserBranch *branch, ParserStateIO *io, ParserValue value
) {
	auto const vclass = ParserValue_class(value);

	PDBG_ENTER(ParserValueClass_str[vclass]);

	switch (vclass) {
		default:
			return ParserRes_Reject;

		case ParserValueClass_Type: {
			auto const type = *(const Type*)ParserValue_value(value);

			PDBG_BEGIN();

			PDBG_(Type_asFmt(type));
			auto const extent = ParserValue_extent(value);
			if (extent) {
				PDBG_(" ",SourceExtent_asFmt(extent));
			}

			PDBG_END();

			goto accept;
		}
	}

	accept:;
	PDBG_EXIT();
	return ParserRes_Accept;


	PDBG_EXIT()
	return ParserRes_Ok;
}

[[nodiscard]]
ParserRes ParserState_None_invoke(
	Ptr this, ParserBranch *ctx, ParserStateIO *io
) {
	PDBG_ENTER();

	auto const res = ParserState_branch(this, ctx, io, &ParserState_None_valuehandler);
	switch (ParserRes_strip(res)) {
		default:
		case ParserRes_Reject:
			goto fwd_res;

		case ParserRes_Accept:
		case ParserRes_Ok:
	}

	PDBG_EXIT();
	return ParserRes_Ok;


	fwd_res:;
	PDBG_EXIT();
	return res;
}
