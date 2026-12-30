#ifndef TypeSet_SAFE
	#define TypeSet_SAFE BUILD_SAFE
#endif

typedef u32 TypeSetSize;
constexpr auto TypeSetSize_width = 32;
constexpr auto TypeSetSize_max = u32_max;

typedef struct {
	Type type;
	TypeHash hash;
	Type *src;
} TypeSetElement;

constexpr TypeHash TypeSet_hashbase = TypeHash_base;

typedef struct {
	Alc alc;
	TypeSetElement *elements;
	TypeSetSize size;
	TypeSetSize capacity;
} TypeSet;

typedef u32 TypeSetArgs; enum {
	// treat types af if parent was of this storage class
	FIELD_DEF(TypeSet_Sc, TypeSc_width),
	FLAGS_DEF(TypeSet,
		// disable sorting and duplicate elimination and just
		// flatten the types
		Flatten,

		// whether to recurse into UnionType
		Shallow,

		// whether to include source pointer on non const types
		Consume,

		// whether to replace types already in set
		// with equal type that has preferable storage class
		// for example copy -> const
		Promote,

		// whether to inherit stronger storage class from
		// parent type
		Inherit
	)
};

[[nodiscard]]
AlcRes TypeSet_init(TypeSet *this, Alc alc, TypeSetSize reserve) {
	this->alc = alc;
	this->size = 0;

	if (reserve) {
		usize alcsize = reserve * sizeof(TypeSetElement);
		auto const ptr = Alc_invoke(alc,
			AlcReq_new(alcsize, _Alignof(TypeSetElement), false)
		, &alcsize, nullptr);
		auto const res = AlcPtr_getres(ptr);
		if (res) return res;

		auto const capacity = alcsize / sizeof(TypeSetElement);
		if (capacity > TypeSetSize_max)
			return AlcRes_ErrOverflow;

		this->capacity = (TypeSetSize)capacity;
		this->elements = (Ptr)ptr;
	} else {
		this->capacity = 0;
		this->elements = nullptr;
	}

	return AlcRes_Ok;
}

[[nodiscard]]
AlcRes TypeSet_destroy(TypeSet *this) {
	auto const elements = this->elements;
	if (elements)
		AlcRes_FWD(Alc_delete(this->alc, elements));

	this->size = 0;
	this->capacity = 0;

	return AlcRes_Ok;
}

[[nodiscard]]
AlcRes TypeSet_resize_(TypeSet *this, TypeSetSize new_capacity) {
	auto const elements = this->elements;
	AlcReq req =
		AlcReq_size(sizeof(TypeSetElement) * new_capacity) |
		AlcReq_align(_Alignof(TypeSetElement))
	;

	if (elements)
		req |= FIELD(AlcIntent, Resize);
	else
		req |= FIELD(AlcIntent, New);


	auto const ptr = Alc_invoke(this->alc, req, nullptr, elements);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	this->elements = (Ptr)ptr;
	this->capacity = new_capacity;
	return AlcRes_Ok;
}

TypeSc TypeSet_resolvesc_(TypeSc parent, TypeSc child) {
	#if TypeSet_SAFE
		ASSERT(parent != TypeSc_Enum);
	#endif

	if (child == TypeSc_Enum) return TypeSc_Enum;

	if (parent == TypeSc_Const) return TypeSc_Const;
	if (child == TypeSc_Const) return TypeSc_Const;

	if (parent == TypeSc_Copy) return child;
	if (child == TypeSc_Copy) return parent;

	return child;
}

bool TypeSet_promote_(TypeSc from, TypeSc to) {
	if (from == TypeSc_Enum) return false;

	#if TypeSet_SAFE
		ASSERT(to != TypeSc_Enum);
	#endif

	if (from == TypeSc_Const) return false;
	if (to == TypeSc_Const) return true;

	if (from == TypeSc_Move) return false;
	if (to == TypeSc_Move) return true;

	if (to == TypeSc_Clone) return false;
	if (from == TypeSc_Clone) return true;

	return false;
}
