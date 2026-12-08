TEST(ZZ) {
	usize buffer_size = 1024 * 1024 * 64; // 128MB

	ubyte *buffer = AlcPtr_UNWRAP(
		Alc_invoke(OsAlc,
			AlcReq_new(buffer_size, 0, true)
		, &buffer_size, nullptr)
	);

	BumpAlc bump_alc;
	BumpAlc_init(&bump_alc, buffer, buffer_size);
	Alc alc = BumpAlc_asAlc(&bump_alc);

	TypeSet set;
	TypeSet_init(&set, alc, 0);

	auto const Int = PrimitiveType_asType(PrimitiveType_Int);
	auto const Const = PrimitiveType_asType(PrimitiveType_Const);

	auto const ConstInt =
		QualifierType_asType(
			AlcPtr_UNWRAP(QualifierType_create(alc, Int, Const))
		)
	;

	Type types[] = {
		ConstInt, Int, Int, Int, Int, ConstInt, ConstInt,
		Int, Int, Int, Int, ConstInt, ConstInt,
	};

	AlcRes_ASSERT(TypeSet_add(&set, types, _Countof(types), 0));

	auto it = set.elements;
	auto const end = it + set.size;

	for (; it < end; it++) {
		PRINTA(ctx->log, Type_asFmt(it->type), "\n");
	}
	PRINTA(ctx->log, "size=", set.size, "\n");

	return 0;
}
