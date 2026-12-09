typedef struct {
	ArcState arc;
	Alc alc;

	usize data_size;
	u16 name_size;
	_Alignas(usize) ubyte data[];
} SourceData;

usize SourceData_ZZallocsize(usize data_size, u16 name_size) {
	return __builtin_offsetof(SourceData, data) + data_size + name_size;
}

typedef struct {
	Arc value;
} SourceRef;

const SourceData *SourceRef_data(SourceRef ref) {
	return (const SourceData*)Arc_state(ref.value);
}

AlcRes SourceRef_release(SourceRef ref) {
	if (!Arc_release(ref.value)) return AlcRes_Ok;

	auto const this = (SourceData*)Arc_state(ref.value);
	return Alc_delete(this->alc, this);
}

SourceRef SourceRef_copy(SourceRef ref) {
	return (SourceRef){ .value = Arc_copy(ref.value) };
}

SourceRef SourceRef_weak(SourceRef ref) {
	return (SourceRef){ .value = Arc_weak(ref.value) };
}

SourceRef SourceRef_const(SourceRef ref) {
	return (SourceRef){ .value = Arc_const(ref.value) };
}




String Source_name(const SourceData *this) {
	return (String) {
		.data = this->data + this->data_size,
		.size = (this->name_size)
	};
}

const ubyte *Source_at(const SourceData *this, usize offset) {
	#if BUILD_SAFE
		ASSERT(offset <= this->data_size);
	#endif

	return this->data + offset;
}

const ubyte *Source_end(const SourceData *this) {
	return this->data + this->data_size;
}

String Source_at(Source rthis, usize offset) {
	auto this = Source_data(rthis);

	#if BUILD_SAFE
		if (this->data + offset > this->data_end) PANIC("offset overflow");
	#endif

	return (StringSpan) {
		.begin = this->data + offset,
		.end = this->data_end
	};
}

AlcRes Source_create(
	Alc alc,
	const ubyte *name, u16 name_size,
	const ubyte *data, usize data_size,
	SourceData *result
) {
	AlcReq req = {
		.intent = AlcIntent_New,
		.size = SourceData_ZZallocsize(data_size, name_size),
		.align = _Alignof(SourceData)
	};

	auto ptr = Alc_invoke(alc, &req, nullptr, nullptr);
	auto res = AlcPtr_getres(ptr);
	if (res) return res;

	auto this = (SourceData*)ptr;
	auto data_end = this->data + data_size;
	this->alc = alc;
	this->name_size = name_size;
	this->data_end = data_end;
	memcpy(this->data, data, data_size);
	memcpy(data_end, name, name_size);

	*result = (Source) { .ref = Arc_init(&this->arc) };
	return AlcRes_Ok;
}
