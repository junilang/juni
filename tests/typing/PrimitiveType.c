TEST(ZZ) {
	ubyte buffer[2048];
	BumpAlc bump_alc;
	BumpAlc_init(&bump_alc, buffer, sizeof(buffer));
	Alc alc = BumpAlc_asAlc(&bump_alc);

	auto const Int = PrimitiveType_asType(PrimitiveType_Int);
	auto const Const = PrimitiveType_asType(PrimitiveType_Const);

	Type A = Type_move(QualifierType_asType(AlcPtr_UNWRAP(QualifierType_create(alc, Int, Const))));
	Type T = PointerType_asType(AlcPtr_UNWRAP(PointerType_create(alc, A)));

	TypeInfo info;
	Type_info(T, VirtualArch, &info);
	auto const hash = Type_hash(T, TypeHash_base);

	PRINTA(ctx->log, Type_asFmt(T)," hash=",hash," size=",info.size," align=",info.align,"\n");

	AlcRes_ASSERT(Type_destroy(T, alc));
	return 0;
}
