typedef struct {
	Type type;
	Type qual;
} QualifierType;

static_assert(_Alignof(QualifierType) >= Type_align);

SinkRes QualifierType_fmt(const QualifierType *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, Type_asFmt(this->type),"[",Type_asFmt(this->qual),"]");
}

IFmt_GENERATE(QualifierType, const QualifierType*)

IType_DECLARE(QualifierType, QualifierType*)

Fmt QualifierType_asTypeFmt(TypePtr vthis) {
	return QualifierType_asFmt(TypePtr_ptr(vthis));
}

AlcRes QualifierType_copy(TypePtr vthis, Alc alc, Type *out_copy) {
	auto const sc = TypePtr_sc(vthis);
	const QualifierType *this = TypePtr_ptr(vthis);

	Type type = this->type;
	Type qual = this->qual;

	switch (sc) {
		default:
			UNREACHABLE(Type_VALIDATE_SC);

		case TypeSc_Clone:
			type = Type_clone(type);
			qual = Type_clone(qual);
			[[fallthrough]];
		case TypeSc_Copy:
	}

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(QualifierType), _Alignof(QualifierType), Type_SAFE)
	, nullptr, nullptr);
	auto res = AlcPtr_get(ptr);
	if (res) return res;

	auto const copy = (QualifierType*)ptr;
	res = Type_copy(type, alc, &copy->type);
	if (res) return res;
	res = Type_copy(qual, alc, &copy->qual);
	if (res) return res;

	*out_copy = QualifierType_asType(copy);

	return AlcRes_Ok;
}

AlcRes QualifierType_destroy(TypePtr vthis, Alc alc) {
	QualifierType *this = TypePtr_ptr(vthis);
	auto res = Type_destroy(this->type, alc);
	if (res) return res;
	res = Type_destroy(this->qual, alc);
	if (res) return res;

	return AlcPtr_get(Alc_invoke(alc, AlcReq_delete, nullptr, this));
}

bool QualifierType_matchfrom(TypePtr vthis, Type other) {
	PANIC("TODO");
}

bool QualifierType_matchto(TypePtr vthis, Type other) {
	PANIC("TODO");
}

TypeHash QualifierType_hash(TypePtr vthis, TypeHash base) {
	const QualifierType *this = TypePtr_ptr(vthis);
	return Type_hash(this->type, Type_hash(this->qual, base));
}

bool QualifierType_equal(TypePtr vthis, TypePtr vother) {
	const QualifierType *this = TypePtr_ptr(vthis);
	const QualifierType *other = TypePtr_ptr(vother);
	return Type_equal(this->type, other->type) && Type_equal(this->qual, other->qual);
}

TypeAttrib QualifierType_attrib(TypePtr vthis) {
	const QualifierType *this = TypePtr_ptr(vthis);
	return Type_modattrib(this->qual, Type_attrib(this->type));
}

TypeAttrib QualifierType_modattrib(TypePtr vthis, TypeAttrib base) {
	UNREACHABLE(Type_SAFE);
}


void QualifierType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	const QualifierType *this = TypePtr_ptr(vthis);
	Type_info(this->type, arch, out_info);
	Type_modinfo(this->qual, arch, out_info);
}

void QualifierType_modinfo(TypePtr vthis, const Arch *arch, TypeInfo *io_info) {
	UNREACHABLE(Type_SAFE);
}

IType_GENERATE_KNOWN(QualifierType, QualifierType*)

AlcPtr QualifierType_create(Alc alc, Type type, Type qual) {
	#if Type_SAFE
		ASSERT(Type_isqualifier(qual));
		ASSERT(!NullType_is(type));
	#endif

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(sizeof(QualifierType), _Alignof(QualifierType), Type_SAFE)
	, nullptr, nullptr);
	if (AlcPtr_check(ptr)) return ptr;
	auto const this = (QualifierType*)ptr;

	auto res = Type_copy(type, alc, &this->type);
	if (res) return AlcPtr_set(res);

	res = Type_copy(qual, alc, &this->qual);
	if (res) return AlcPtr_set(res);

	return (AlcPtr)this;
}
