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
	auto const type = this->type;

	PDBG_ENTER(Type_asFmt(type));

	auto const vclass = ParserValue_class(value);
	auto const extent = ParserValue_extent(value);

	PDBG_BEGIN(ParserValueClass_str[vclass]);
	if (extent)
		PDBG_(" ",SourceExtent_asFmt(extent));

	PDBG_END();

	auto const type_isqual = Type_isqualifier(type);
	// TODO use temp allocator
	auto const alc = ctx->state_alc;

	switch (vclass) {
		case ParserValueClass_Type: {
			auto const other = *(const Type*)ParserValue_value(value);
			auto const other_isqual = Type_isqualifier(other);

			PDBG(Type_asFmt(other));

			if (type_isqual) {
				ParserState_Type next_state;

				if (other_isqual) {
					// if both types are qualifiers, combine them into a union type
					TypeSet set;
					ParserRes_FWD_AlcRes(0,
						TypeSet_init(&set, alc, 2)
					);

					Type types[] = {
						type, other
					};

					ParserRes_FWD_AlcRes(0,
						TypeSet_add(&set,
							types, _Countof(types),
							FIELD_SET(TypeSet_Sc, TypeSc_Copy)
						)
					);

					UnionType *utype = ParserRes_FWD_AlcPtr(0,
						UnionType_create(alc, &set)
					);

					next_state.type = UnionType_asType(utype);
					next_state.type_rc = Rc_init(
						ParserRes_FWD_AlcPtr(0, Alc_NEW(alc, RcState))
					);

				} else { // !other_isqual
					QualifierType *qtype = ParserRes_FWD_AlcPtr(0,
						QualifierType_create(alc, other, type)
					);

					next_state.type = QualifierType_asType(qtype);
					next_state.type_rc = Rc_init(
						ParserRes_FWD_AlcPtr(0, Alc_NEW(alc, RcState))
					);
				}

				auto const res = ParserState_Type_invoke(
					ParserState_init(&next_state, ParserStateClass_Type),
					ctx, io
				);

				PDBG_RETURN(res);

			} else { // !type_isqual
				// TODO log error
				PDBG_RETURN(ParserRes_Reject);
			}
		}

		default:
	}

	PDBG_RETURN(ParserRes_Reject);
}

[[nodiscard]]
ParserRes ParserState_Type_invoke(
	ParserState vthis, ParserBranch *ctx, ParserStateIO *io
) {
	return ParserState_branch(vthis, ctx, io, &ParserState_Type_valuehandler);
}
