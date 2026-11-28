ENUM_GENERATE(PrimitiveType, u8,
	Const,
	Int
)

const TypeInfo PrimitiveType_infodata[ENUM_SIZE(PrimitiveType)] = {
	[PrimitiveType_Int] = { .size = sizeof(int), .align= _Alignof(int) }
};

const TypeAttrib PrimitiveType_attribdata[ENUM_SIZE(PrimitiveType)] = {
	[PrimitiveType_Const] = FLAGS(TypeAttrib, Qualifier)
};

SinkRes PrimitiveType_fmt(PrimitiveType this, FmtSpec spec, Sink sink) {
	auto const s = PrimitiveType_str[this];
	return Sink_write(sink, s.data, s.size);
}

IFmt_GENERATE(PrimitiveType, PrimitiveType)

Fmt PrimitiveType_asTypeFmt(TypePtr vthis) {
	return PrimitiveType_asFmt((PrimitiveType)TypePtr_enum(vthis));
}

bool PrimitiveType_lmatch(TypePtr vthis, Type other) {
	return false;
}

bool PrimitiveType_rmatch(TypePtr vthis, Type other) {
	return false;
}

TypeAttrib PrimitiveType_attrib(TypePtr vthis, TypeAttrib base) {
	auto const this = (PrimitiveType)TypePtr_enum(vthis);
	return PrimitiveType_attribdata[this];
}

void PrimitiveType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	auto const this = (PrimitiveType)TypePtr_enum(vthis);
	memcpy(out_info, &PrimitiveType_infodata[this], sizeof(TypeInfo));
}

IType_GENERATE_ENUM_KNOWN(PrimitiveType, PrimitiveType)
