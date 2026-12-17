#ifndef ParserState_PTRTAG
	#define ParserState_PTRTAG PTRTAG
#endif

#define ParserState_XS \
	None, Type

ENUM_GENERATE(ParserStateClass, u8, ParserState_XS)

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} ParserState;

#if ParserState_PTRTAG
	#define ParserState_HEADER

	ParserStateClass ParserState_class(ParserState this) {
		return (ParserStateClass)ptrread(this.value);
	}

	Ptr ParserState_data(ParserState this) {
		return ptrstrip(this.value);
	}

	ParserState ParserState_init(Ptr this, ParserStateClass class) {
		return (ParserState){ .value = ptrtag(this, class) };
	}

#else
	#define ParserState_HEADER \
		ParserStateClass class__;

	ParserStateClass ParserState_class(ParserState this) {
		return *(ParserStateClass*)this.value;
	}

	Ptr ParserState_data(ParserState this) {
		return this.value;
	}

	ParserState ParserState_init(Ptr this, ParserStateClass class) {
		*(ParserStateClass*)this = class;
		return (ParserState){ .value = this };
	}

#endif

typedef struct {
	SourcePos src_pos;
	const SourceData *src;

	Trie symdb;
} ParserStateIO;

[[nodiscard]]
ParserRes ParserState_invoke(
	ParserState this, ParserBranch *branch, ParserStateIO *io
);

[[nodiscard]]
AlcRes ParserState_copy(
	ParserState this, Alc alc, ParserState *out_copy
);

[[nodiscard]]
AlcRes ParserState_destroy(
	ParserState this, Alc alc
);

Fmt ParserState_asFmt(ParserState this);

typedef ParserRes (*ParserState_ValueHandler)(
	Ptr this, ParserBranch *branch, ParserStateIO *io, ParserValue value
);
