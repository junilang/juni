#ifndef Trie_SAFE
	#define Trie_SAFE BUILD_SAFE
#endif

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} Trie;

typedef u8 TrieFlag; enum {
	FLAGS_DEF(TrieFlag,
		Branch,
		Occupied,
		Const
	),
	TrieFlag_width
};

constexpr usize Trie_flagmask = FIELD_MASK_LOWER(usize, TrieFlag_width);
constexpr auto Trie_minalign = Trie_flagmask + 1;

typedef struct {
	Ptr value;
	u64 map[4];
	Trie next[];
} TrieBranch;

static_assert(_Alignof(TrieBranch) >= Trie_minalign);

usize TrieBranch_allocsize(u8 nbranches) {
	return __builtin_offsetof(TrieBranch, next) + (nbranches * sizeof(Trie));
}

typedef u32 TrieSize;
typedef struct {
	Ptr value;
	Trie next;
	TrieSize data_size;
	u8 data[];
} TrieSegment;

static_assert(_Alignof(TrieSegment) >= Trie_minalign);

usize TrieSegment_allocsize(TrieSize size) {
	return __builtin_offsetof(TrieSegment, data) + (size * sizeof(u8));
}

constexpr Trie Trie_null = { .value = nullptr };

bool Trie_isnull(Trie this) {
	return !this.value;
}

bool Trie_iserr(Trie this) {
	return AlcPtr_check(this.value);
}

AlcRes Trie_geterr(Trie this) {
	return AlcPtr_get(this.value);
}
