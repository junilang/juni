typedef struct {
	Type type;
} PointerType;

static_assert(_Alignof(PointerType) >= Type_align);

SinkRes PointerType_fmt(const PointerType *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, "@", Type_asFmt(this->type));
}

IFmt_GENERATE(PointerType, const PointerType*)

IType_DECLARE(PointerType, PointerType*)

Fmt PointerType_asTypeFmt(TypePtr vthis) {
	return PointerType_asFmt(TypePtr_ptr(vthis));
}

AlcRes PointerType_copy(TypePtr vthis, Alc alc, Type *out_copy) {
	auto const sc = TypePtr_sc(vthis);
	const PointerType *this = TypePtr_ptr(vthis);

	Type type = this->type;

	switch (sc) {
		default:
			UNREACHABLE(Type_VALIDATE_SC);

		case TypeSc_Clone:
			type = Type_clone(type);
			[[fallthrough]];
		case TypeSc_Copy:
	}

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(PointerType), _Alignof(PointerType), Type_SAFE)
	, nullptr, nullptr);
	auto res = AlcPtr_get(ptr);
	if (res) return res;

	auto const copy = (PointerType*)ptr;
	res = Type_copy(type, alc, &copy->type);
	if (res) return res;

	*out_copy = PointerType_asType(copy);

	return AlcRes_Ok;
}

AlcRes PointerType_destroy(TypePtr vthis, Alc alc) {
	PointerType *this = TypePtr_ptr(vthis);
	auto res = Type_destroy(this->type, alc);
	if (res) return res;

	return AlcPtr_get(Alc_invoke(alc, AlcReq_delete, nullptr, this));
}

bool PointerType_matchfrom(TypePtr vthis, Type other) {
	PANIC("TODO");
}

bool PointerType_matchto(TypePtr vthis, Type other) {
	PANIC("TODO");
}

TypeHash PointerType_hash(TypePtr vthis, TypeHash base) {
	const PointerType *this = TypePtr_ptr(vthis);
	return Type_hash(this->type, base);
}

bool PointerType_equal(TypePtr vthis, TypePtr vother) {
	const PointerType *this = TypePtr_ptr(vthis);
	const PointerType *other = TypePtr_ptr(vother);
	return Type_equal(this->type, other->type);
}

TypeAttrib PointerType_attrib(TypePtr vthis) {
	return 0;
}

TypeAttrib PointerType_modattrib(TypePtr vthis, TypeAttrib base) {
	UNREACHABLE(Type_SAFE);
}

void PointerType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	out_info->size = arch->dataptr_size;
	out_info->align = arch->dataptr_align;
}

void PointerType_modinfo(TypePtr vthis, const Arch *arch, TypeInfo *io_info) {
	UNREACHABLE(Type_SAFE);
}

IType_GENERATE_KNOWN(PointerType, PointerType*)

AlcPtr PointerType_create(Alc alc, Type type) {
	#if Type_SAFE
		ASSERT(!NullType_is(type));
	#endif

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(PointerType), _Alignof(PointerType), Type_SAFE)
	, nullptr, nullptr);
	if (AlcPtr_check(ptr)) return ptr;
	auto const this = (PointerType*)ptr;

	auto res = Type_copy(type, alc, &this->type);
	if (res) return AlcPtr_set(res);

	return (AlcPtr)this;
}
