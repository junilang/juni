#ifndef Trie_SAFE
	#define Trie_SAFE BUILD_SAFE
#endif

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} Trie;

typedef u8 TrieTag; enum {
	FLAGS_DEF(Trie,
		Branch,
		Occupied,
		Const
	),
	Trie_tagwidth
};

constexpr usize Trie_tagmask = FIELD_MASK_LOWER(usize, Trie_tagwidth);
constexpr auto Trie_minalign = Trie_tagmask + 1;

typedef struct {
	Ptr value;
	u64 map[4];
	Trie next[];
} TrieBranch;

static_assert(_Alignof(TrieBranch) >= Trie_minalign);

static_assert(uint_width > 8);
usize TrieBranch_alcsize(uint nbranches) {
	return __builtin_offsetof(TrieBranch, next) + (nbranches * sizeof(Trie));
}

typedef u32 TrieSize;
constexpr auto TrieSize_width = 32;
constexpr auto TrieSize_max = u32_max;
typedef struct {
	Ptr value;
	Trie next;
	TrieSize size;
	u8 data[];
} TrieSegment;

static_assert(_Alignof(TrieSegment) >= Trie_minalign);
static_assert(ubyte_width == 8);
static_assert(__builtin_offsetof(TrieBranch, value) == __builtin_offsetof(TrieSegment, value));

usize TrieSegment_alcsize(TrieSize size) {
	return __builtin_offsetof(TrieSegment, data) + (size * sizeof(u8));
}

constexpr Trie Trie_null = { .value = nullptr };

bool Trie_isnull(Trie this) {
	return !this.value;
}

#include "TrieRes.h"

Trie Trie_ortag_(Trie this, TrieTag tag) {
	return (Trie){ .raw_value = this.raw_value | tag };
}

bool Trie_isconst(Trie this) {
	return this.raw_value & FLAG(Trie_Const);
}

bool Trie_isoccupied(Trie this) {
	return this.raw_value & FLAG(Trie_Occupied);
}

bool Trie_isbranch(Trie this) {
	return this.raw_value & FLAG(Trie_Branch);
}

Trie Trie_const(Trie this) {
	return (Trie){ .raw_value = this.raw_value | FLAG(Trie_Const) };
}

Trie Trie_upcast_(Ptr data, TrieTag tag) {
	#if Trie_SAFE
		ASSERT(!((usize)data & Trie_tagmask), "data not aligned");
	#endif
	return (Trie){ .raw_value = (usize)data | tag };
}

bool Trie_equal(Trie this, Trie other) {
	return !((this.raw_value ^ other.raw_value) & FLAG_CLEAR(Trie_Const));
}

Ptr Trie_data(Trie this) {
	return (Ptr)(this.raw_value & (~Trie_tagmask));
}

Ptr Trie_value(Trie this) {
	#if Trie_SAFE
		ASSERT(Trie_isoccupied(this));
	#endif

	return *(Ptr*)Trie_data(this);
}

TrieRes TrieBranch_set_(Trie this, Alc alc, Ptr value, const u8 *segment, TrieSize segment_size);
TrieRes TrieSegment_set_(Trie this, Alc alc, Ptr value, const u8 *segment, TrieSize segment_size);
TrieRes Trie_set_(Trie this, Alc alc, Ptr value, const u8 *segment, TrieSize segment_size) {
	#if Trie_SAFE
		ASSERT(!Trie_isnull(this));
	#endif

	if (Trie_isbranch(this))
		return TrieBranch_set_(this, alc, value, segment, segment_size);
	else
		return TrieSegment_set_(this, alc, value, segment, segment_size);
}

TrieRes TrieBranch_unset_(Trie this, Alc alc, const u8 *segment, TrieSize segment_size);
TrieRes TrieSegment_unset_(Trie this, Alc alc, const u8 *segment, TrieSize segment_size);
TrieRes Trie_unset_(Trie this, Alc alc, const u8 *segment, TrieSize segment_size) {
	#if Trie_SAFE
		ASSERT(!Trie_isnull(this));
	#endif

	if (Trie_isbranch(this))
		return TrieBranch_unset_(this, alc, segment, segment_size);
	else
		return TrieSegment_unset_(this, alc, segment, segment_size);
}

AlcRes TrieBranch_destroy_(Trie this, Alc alc);
AlcRes TrieSegment_destroy_(Trie this, Alc alc);
AlcRes Trie_destroy_(Trie this, Alc alc) {
	#if Trie_SAFE
		ASSERT(!Trie_isnull(this));
	#endif

	if (Trie_isconst(this))
		return AlcRes_Ok;

	if (Trie_isbranch(this))
		return TrieBranch_destroy_(this, alc);
	else
		return TrieSegment_destroy_(this, alc);
}

SinkRes TrieBranch_fmt_(Trie this, FmtSpec spec, Sink sink, TrieSize depth);
SinkRes TrieSegment_fmt_(Trie this, FmtSpec spec, Sink sink, TrieSize depth);
SinkRes Trie_fmt_(Trie this, FmtSpec spec, Sink sink, TrieSize depth) {
	#if Trie_SAFE
		ASSERT(!Trie_isnull(this));
	#endif

	if (Trie_isbranch(this))
		return TrieBranch_fmt_(this, spec, sink, depth);
	else
		return TrieSegment_fmt_(this, spec, sink, depth);
}

#define XALC(size_) ({ \
	auto const ptr__ = Alc_invoke(alc, \
		AlcReq_new((size_), Trie_minalign, Trie_SAFE) \
	, nullptr, nullptr); \
	if (AlcPtr_getres(ptr__)) return TrieRes_setresptr(ptr__); \
	(Ptr)ptr__; \
})

#define XRESIZE(mem, size_) ({ \
	auto const ptr__ = Alc_invoke(alc, \
		AlcReq_resize((size_), Trie_minalign, Trie_SAFE) \
	, nullptr, (mem)); \
	if (AlcPtr_getres(ptr__)) return TrieRes_setresptr(ptr__); \
	(Ptr)ptr__; \
})

#define XUNWRAP(res) ({ \
	auto const res__ = (res); \
	if (TrieRes_getres(res__)) return res__; \
	TrieRes_getvalue(res__); \
})

#define XRETURN(value) return TrieRes_setvalue(value)

TrieRes Trie_createstub_(Alc alc, Ptr value) {
	TrieSegment *const this = XALC(TrieSegment_alcsize(0));
	this->next = Trie_null;
	this->value = value;
	this->size = 0;
	XRETURN(Trie_upcast_(this, FLAG(Trie_Occupied)));
}

TrieRes Trie_create_(Alc alc, Ptr value, const u8 *segment, TrieSize segment_size) {
	#if Trie_SAFE
		ASSERT(segment_size != 0);
	#endif

	TrieSegment *const this = XALC(TrieSegment_alcsize(segment_size));

	auto const stub = XUNWRAP(Trie_createstub_(alc, value));

	this->next = stub;
	this->value = nullptr;
	this->size = segment_size;
	memcpy(this->data, segment, segment_size);
	XRETURN(Trie_upcast_(this, 0));
}

TrieRes Trie_create(Alc alc, Ptr value, const u8 *segment, TrieSize segment_size) {
	if (segment_size == 0)
		return Trie_createstub_(alc, value);

	return Trie_create_(alc, value, segment, segment_size);
}

#include "TrieBranch.h"
#include "TrieSegment.h"

#if !LSP
	#undef XALC
	#undef XRESIZE
	#undef XUNWRAP
#endif

TrieRes Trie_set(Trie this, Alc alc, Ptr value, const u8 *segment, TrieSize segment_size) {
	if (Trie_isnull(this))
		return Trie_create(alc, value, segment, segment_size);

	return Trie_set_(this, alc, value, segment, segment_size);
}

TrieRes Trie_unset(Trie this, Alc alc, const u8 *segment, TrieSize segment_size) {
	if (Trie_isnull(this))
		XRETURN(Trie_null);

	return Trie_unset_(this, alc, segment, segment_size);
}

AlcRes Trie_destroy(Trie this, Alc alc) {
	if (Trie_isnull(this) || Trie_isconst(this))
		return AlcRes_Ok;

	return Trie_destroy_(this, alc);
}

SinkRes Trie_fmt(Trie this, FmtSpec spec, Sink sink) {
	if (Trie_isnull(this))
		return Sink_write(sink, STR("Trie_null\n"));

	auto const res = Trie_fmt_(this, spec, sink, 1);
	if (res) return res;
	return Sink_write(sink, STR("\n"));
}
