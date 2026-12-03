typedef u32 TypeSetSize;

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
