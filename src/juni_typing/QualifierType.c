typedef struct {
	Type qual;
	Type type;
} QualifierType;

SinkRes QualifierType_fmt(const QualifierType *this, FmtSpec spec, Sink sink) {
	return PRINT(sink, Type_asFmt(this->type),"[",Type_asFmt(this->qual),"]");
}

IFmt_GENERATE(QualifierType, const QualifierType*)

IType_DECLARE(QualifierType, QualifierType*)

Fmt QualifierType_asTypeFmt(TypePtr vthis) {
	return QualifierType_asFmt(TypePtr_ptr(vthis));
}

bool QualifierType_lmatch(TypePtr vthis, Type other) {
	// TODO
	return false;
}

bool QualifierType_rmatch(TypePtr vthis, Type other) {
	// TODO
	return false;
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

TypeAttrib QualifierType_attrib(TypePtr vthis, TypeAttrib base) {
	const QualifierType *this = TypePtr_ptr(vthis);
	return Type_attrib(this->qual, Type_attrib());
}
