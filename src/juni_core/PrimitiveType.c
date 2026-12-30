ENUM_GENERATE(PrimitiveType, u8,
	Const, Int,
	TestQual1, TestQual2, TestQual3
)

const TypeInfo PrimitiveType_infodata[ENUM_SIZE(PrimitiveType)] = {
	[PrimitiveType_Int] = { .size = sizeof(int), .align= _Alignof(int) }
};

const TypeAttrib PrimitiveType_attribdata[ENUM_SIZE(PrimitiveType)] = {
	[PrimitiveType_Const] = FLAGS(TypeAttrib, Qualifier),
	[PrimitiveType_TestQual1] = FLAGS(TypeAttrib, Qualifier),
	[PrimitiveType_TestQual2] = FLAGS(TypeAttrib, Qualifier),
	[PrimitiveType_TestQual3] = FLAGS(TypeAttrib, Qualifier)
};

SinkRes PrimitiveType_fmt(PrimitiveType this, FmtSpec spec, Sink sink) {
	auto const s = PrimitiveType_str[this];
	return Sink_write(sink, s.data, s.size);
}

IFmt_GENERATE(PrimitiveType, PrimitiveType)

Fmt PrimitiveType_asTypeFmt(TypePtr vthis) {
	return PrimitiveType_asFmt((PrimitiveType)TypePtr_enum(vthis));
}

bool PrimitiveType_matchfrom(TypePtr vthis, Type other) {
	PANIC("TODO");
}

bool PrimitiveType_matchto(TypePtr vthis, Type other) {
	PANIC("TODO");
}

TypeAttrib PrimitiveType_attrib(TypePtr vthis) {
	auto const this = (PrimitiveType)TypePtr_enum(vthis);
	return PrimitiveType_attribdata[this];
}

TypeAttrib PrimitiveType_modattrib(TypePtr vthis, TypeAttrib base) {
	return base;
}

void PrimitiveType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	auto const this = (PrimitiveType)TypePtr_enum(vthis);
	memcpy(out_info, &PrimitiveType_infodata[this], sizeof(TypeInfo));
}

void PrimitiveType_modinfo(TypePtr vthis, const Arch *arch, TypeInfo *io_info) {};

IType_GENERATE_ENUM_KNOWN(PrimitiveType, PrimitiveType)
