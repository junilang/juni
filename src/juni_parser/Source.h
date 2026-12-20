typedef struct {
	ArcState arc;
	Alc alc;

	usize data_size;
	u16 name_size;
	_Alignas(usize) ubyte data[];
} SourceData;

usize SourceData_alcsize(usize data_size, u16 name_size) {
	return __builtin_offsetof(SourceData, data) + data_size + name_size;
}

typedef struct {
	Arc value;
} SourceRef;

constexpr SourceRef SourceRef_null = { .value = ConstArc };

const SourceData *SourceRef_data(SourceRef ref) {
	return (const SourceData*)Arc_state(ref.value);
}

bool SourceRef_isnull(SourceRef this) {
	return SourceRef_data(this) == nullptr;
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

AlcRes Source_create(
	Alc alc,
	const ubyte *name, u16 name_size,
	const ubyte *data, usize data_size,
	SourceRef *result
) {
	auto const ptr = Alc_invoke(alc,
		AlcReq_new(SourceData_alcsize(data_size, name_size), _Alignof(SourceData), false)
	, nullptr, nullptr);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	auto const this = (SourceData*)ptr;
	this->alc = alc;
	this->name_size = name_size;
	this->data_size = data_size;

	memcpy(this->data, data, data_size);
	memcpy(this->data + data_size, name, name_size);

	*result = (SourceRef){ .value = Arc_init(&this->arc) };
	return AlcRes_Ok;
}
