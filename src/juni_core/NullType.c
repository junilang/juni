SinkRes NullType_fmt(u32 this, FmtSpec spec, Sink sink) {
	return Sink_write(sink, STR("Null"));
}

IFmt_GENERATE(NullType, u32);

Fmt NullType_asTypeFmt(TypePtr vthis) {
	return NullType_asFmt((u32)TypePtr_enum(vthis));
}

bool NullType_matchfrom(TypePtr vthis, Type other) {
	return false;
}

bool NullType_matchto(TypePtr vthis, Type other) {
	return false;
}

TypeAttrib NullType_attrib(TypePtr vthis) {
	return 0;
}

TypeAttrib NullType_modattrib(TypePtr vthis, TypeAttrib base) {
	return base;
}

void NullType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	arch->TypeInfo_null(out_info);
}

void NullType_modinfo(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	UNREACHABLE(Type_SAFE);
}

IType_GENERATE_ENUM_KNOWN(NullType, uint)

#if Type_PTRTAG
	#define XCONST constexpr
#else
	#define XCONST const
#endif
	XCONST Type NullType = CONSTEXPR_Type_upcastenum(NullType, 0);

#undef XCONST
