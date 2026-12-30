typedef struct {
	// TODO add hash cache

	TypeSetSize size;
	Type elements[];
} UnionType;

usize UnionType_alcsize(TypeSetSize size) {
	return __builtin_offsetof(UnionType, elements) + (size * sizeof(Type));
}

SinkRes UnionType_fmt(const UnionType *this, FmtSpec spec, Sink sink) {
	auto res = Sink_write(sink, STR("{"));
	if (res) return res;

	auto const size = this->size;

	auto it = this->elements;
	auto const end = it + size;

	res = Fmt_invoke(Type_asFmt(*it), spec, sink);
	if (res) return res;

	it++;
	for (; it < end; it++) {
		res = Sink_write(sink, STR(", "));
		if (res) return res;
		res = Fmt_invoke(Type_asFmt(*it), spec, sink);
		if (res) return res;
	}

	return Sink_write(sink, STR("}"));
}

IFmt_GENERATE(UnionType, const UnionType*)
IType_DECLARE(UnionType, UnionType*)

Fmt UnionType_asTypeFmt(TypePtr vthis) {
	return UnionType_asFmt(TypePtr_ptr(vthis));
}

AlcRes UnionType_copy(TypePtr vthis, Alc alc, Type *out_copy) {
	auto const sc = TypePtr_sc(vthis);
	const UnionType *const this = TypePtr_ptr(vthis);

	bool clone;
	switch (sc) {
		default:
			UNREACHABLE(Type_VALIDATE_SC);
		case TypeSc_Clone:
			clone = true;
			break;
		case TypeSc_Copy:
			clone = false;
			break;
	}

	auto const size = this->size;

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(UnionType_alcsize(size), _Alignof(UnionType), Type_SAFE)
	, nullptr, nullptr);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	auto const copy = (UnionType*)ptr;
	copy->size = size;

	auto it = this->elements;
	auto const end = it + size;
	auto dst = copy->elements;

	if (clone) {
		for (; it < end; it++) {
			auto const res = Type_copy(*it, alc, dst);
			if (res) return res;
			dst++;
		}
	} else {
		for (; it < end; it++) {
			auto const res = Type_copy(Type_clone(*it), alc, dst);
			if (res) return res;
			dst++;
		}
	}

	*out_copy = UnionType_asType(copy);
	return AlcRes_Ok;
}

AlcRes UnionType_destroy(TypePtr vthis, Alc alc) {
	UnionType *const this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		auto const res = Type_destroy(*it, alc);
		if (res) return res;
	}

	return Alc_delete(alc, this);
}

bool UnionType_matchfrom(TypePtr vthis, Type to) {
	const UnionType *const this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		if (!Type_matchfrom(*it, to)) return false;
	}

	return true;
}

bool UnionType_matchto(TypePtr vthis, Type from) {
	const UnionType *const this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		if (Type_matchfrom(from, *it)) return true;
	}

	return false;
}

TypeHash UnionType_hash(TypePtr vthis, TypeHash base) {
	const UnionType *this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		base = Type_hash(*it, base);
	}
	return base;
}

bool UnionType_equal(TypePtr vthis, TypePtr vother) {
	const UnionType *const this = TypePtr_ptr(vthis);
	const UnionType *const other = TypePtr_ptr(vother);

	auto const size = this->size;

	if (size != other->size)
		return false;

	auto it = this->elements;
	auto const end = it + size;
	auto it2 = other->elements;
	for (; it < end; it++) {
		if (!Type_equal(*it, *it2))
			return false;
		it2++;
	}

	return true;
}

TypeAttrib UnionType_attrib(TypePtr vthis) {
	const UnionType *const this = TypePtr_ptr(vthis);

	TypeAttrib result = TypeAttrib_null;

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		result |= Type_attrib(*it);
	}

	return result;
}

TypeAttrib UnionType_modattrib(TypePtr vthis, TypeAttrib base) {
	const UnionType *const this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		base = Type_modattrib(*it, base);
	}

	return base;
}

void UnionType_info(TypePtr vthis, const Arch *arch, TypeInfo *out_info) {
	const UnionType *const this = TypePtr_ptr(vthis);

	arch->TypeInfo_null(out_info);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		TypeInfo info;
		Type_info(*it, arch, &info);
		arch->TypeInfo_union(out_info, &info);
	}
}

void UnionType_modinfo(TypePtr vthis, const Arch *arch, TypeInfo *io_info) {
	const UnionType *const this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		Type_modinfo(*it, arch, io_info);
	}
}

IType_GENERATE_KNOWN(UnionType, UnionType*);

AlcPtr UnionType_create(Alc alc, const TypeSet *set) {
	auto const size = set->size;

	UnionType *this = AlcPtr_FWD(
		Alc_invoke(alc,
			AlcReq_new(UnionType_alcsize(size), _Alignof(UnionType), false),
			nullptr, nullptr
		)
	);

	this->size = size;

	auto it = set->elements;
	auto const end = it + size;
	auto dst = this->elements;
	for (; it < end; it++) {
		auto const src = it->src;
		auto const type = it->type;

		AlcRes_FWDPTR(Type_copy(type, alc, dst));
		dst++;

		if (src) *src = NullType;
	}

	return (AlcPtr)this;
}
