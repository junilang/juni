typedef struct {
	ParserState_HEADER
	Type type;
	Rc type_rc;
} ParserState_Type;

[[nodiscard]]
SinkRes ParserState_Type_fmt(ParserState_Type *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "ParserState_Type(",Type_asFmt(this->type),")");
}

IFmt_GENERATE(ParserState_Type, ParserState_Type*);

[[nodiscard]]
ParserRes ParserState_Type_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
);

[[nodiscard]]
ParserRes ParserState_Type_valuehandler(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io, ParserValue value
) {
	const ParserState_Type *this = ParserState_data(vthis);

	auto const vclass = ParserValue_class(value);
	auto const extent = ParserValue_extent(value);

	PDBG_BEGIN("handle ", ParserValueClass_str[vclass]);
	if (extent)
		PDBG_("@",SourceExtent_asFmt(extent));
	PDBG_(" ");

	auto type = this->type;

	auto const alc = ctx->state_alc;

	switch (vclass) {
		case ParserValueClass_Type: {
			auto const type_isqual = Type_isqualifier(type);
			auto other = *(const Type*)ParserValue_value(value);
			auto const other_isqual = Type_isqualifier(other);

			PDBG_END(Type_asFmt(other));

			if (type_isqual) {
				ParserState_Type next_state;

				if (other_isqual) {
					// if both types are qualifiers, combine them into a union type
					TypeSet set;
					ParserRes_FWD_AlcRes(
						TypeSet_init(&set, alc, 2)
					);

					constexpr TypeSetArgs set_args =
						FIELD_SET(TypeSet_Sc, TypeSc_Copy)
					;

					ParserRes_FWD_AlcRes(
						TypeSet_add(&set, &type, 1, set_args)
					);

					auto const set_size = set.size;

					ParserRes_FWD_AlcRes(
						TypeSet_add(&set, &other, 1, set_args)
					);

					// set size didnt increase after adding new qualifier
					if (set_size == set.size) {
						ParserRes_FWD_AlcRes(TypeSet_destroy(&set));

						// TODO LOG WARNING
						PDBG("redundant qualifier");
						PDBG_RETURN(ParserState_Type_invoke(vthis, ctx, io));
					}

					ParserRes_FWD_AlcRes(
						TypeSet_export(&set, alc, &next_state.type)
					);

					ParserRes_FWD_AlcRes(TypeSet_destroy(&set));

					next_state.type_rc = Rc_init(
						ParserRes_FWD_AlcPtr(Alc_NEW(alc, RcState))
					);

				} else { // !other_isqual
					QualifierType *qtype = ParserRes_FWD_AlcPtr(
						QualifierType_create(alc, other, type)
					);

					next_state.type = QualifierType_asType(qtype);
					next_state.type_rc = Rc_init(
						ParserRes_FWD_AlcPtr(Alc_NEW(alc, RcState))
					);
				}

				auto const res = ParserState_Type_invoke(
					ParserState_init(&next_state, ParserStateClass_Type),
					ctx, io
				);

				if (ParserRes_isbad(res))
					PDBG_RETURN(res);

				if (Rc_release(next_state.type_rc)) {
					ParserRes_FWD_AlcRes(Alc_delete(alc, Rc_state(next_state.type_rc)));
					ParserRes_FWD_AlcRes(Type_destroy(next_state.type, alc));
				}

				PDBG_RETURN(res);

			} else { // !type_isqual
				// TODO log error
				PDBG_RETURN(ParserRes_Reject, "unexpected type");
			}
		}

		default:
			PDBG_END("??");
	}

	PDBG_RETURN(ParserRes_Reject);
}

[[nodiscard]]
ParserRes ParserState_Type_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
) {
	const ParserState_Type *this = ParserState_data(vthis);
	auto const type = this->type;

	PDBG_ENTER(Type_asFmt(type));

	auto res = ParserState_branch(vthis, ctx, io, &ParserState_Type_valuehandler);
	if (ParserRes_isbad(res))
		PDBG_RETURN(res);

	// TODO submit type option

	PDBG_RETURN(res);
}
