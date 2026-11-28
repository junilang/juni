typedef struct {
	TypeSetSize size;
	Type elements[];
} SetType;

static_assert(_Alignof(SetType) >= Type_minalign);

usize SetType_allocsize(TypeSetSize size) {
	return __builtin_offsetof(SetType, elements) + (size * sizeof(Type));
}

SinkRes SetType_fmt(const SetType *this, FmtSpec spec, Sink sink) {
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

IFmt_GENERATE(SetType, const SetType*)
IType_DECLARE(SetType, SetType*)

Fmt SetType_asTypeFmt(TypePtr vthis) {
	return SetType_asFmt(TypePtr_ptr(vthis));
}

AlcPtr SetType_copy_(const SetType *this, Alc alc, bool clone) {
	auto const size = this->size;

	auto const ptr = Alc_invoke(alc,
		AlcReq_new(SetType_allocsize(size), _Alignof(SetType), Type_SAFE)
	, nullptr, nullptr);
	if (AlcPtr_check(ptr)) return ptr;

	auto const copy = (SetType*)ptr;
	copy->size = size;

	auto it = this->elements;
	auto const end = it + size;
	auto dst = copy->elements;

	if (clone) {
		for (; it < end; it++) {
			auto const res = Type_copy(*it, alc, dst);
			if (res) return AlcPtr_set(res);
			dst++;
		}
	} else {
		for (; it < end; it++) {
			auto const res = Type_copy(Type_clone(*it), alc, dst);
			if (res) return AlcPtr_set(res);
			dst++;
		}
	}

	return (AlcPtr)copy;
}

AlcRes SetType_destroy_(TypePtr vthis, Alc alc) {
	SetType *this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		auto const res = Type_destroy(*it, alc);
		if (res) return res;
	}

	return Alc_delete(alc, this);
}

bool SetType_matchfrom(TypePtr vthis, Type other) {
	PANIC("TODO");
}

bool SetType_matchto(TypePtr vthis, Type other) {
	PANIC("TODO");
}

TypeHash SetType_hash(TypePtr vthis, TypeHash base) {
	const SetType *this = TypePtr_ptr(vthis);

	auto it = this->elements;
	auto const end = it + this->size;
	for (; it < end; it++) {
		base = Type_hash(*it, base);
	}
	return base;
}

bool SetType_equal(TypePtr vthis, TypePtr vother) {
	if ()
}

TypeAttrib SetType_attrib(TypePtr vthis) {
	PANIC("TODO");
}
