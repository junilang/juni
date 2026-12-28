#ifndef ParserSymbol_PTRTAG
	#define ParserSymbol_PTRTAG PTRTAG
#endif

#define ParserSymbol_XS \
	Null, Token, Subr, Inline, Type

ENUM_GENERATE(ParserSymbolClass, u8, ParserSymbol_XS)

typedef u16 ParserSymbolInfo; enum {
	FIELD_DEF(ParserSymbolClass, 6),
	FLAGS_DEF(ParserSymbol, Const),
	FIELD_DEF_UNTIL(ParserSymbol_Metadata, 16),
	ParserSymbolInfo_width
};

static_assert(ParserSymbolInfo_width <= 16);

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} ParserSymbol;

#if ParserSymbol_PTRTAG
	static_assert(ParserSymbolInfo_width <= utag_width);

	#define ParserSymbol_HEADER \
		ParserSymbol next__;

	ParserSymbolInfo ParserSymbol_info(ParserSymbol this) {
		return ptrread(this.value);
	}

	Ptr ParserSymbol_data(ParserSymbol this) {
		return ptrstrip(this.value);
	}

	ParserSymbol ParserSymbol_init(Ptr data, ParserSymbolInfo info) {
		return (ParserSymbol){ .value = ptrtag(data, info) };
	}

#else
	#define ParserSymbol_HEADER \
		ParserSymbol next__; \
		ParserSymbolInfo info__;

	typedef struct {
		ParserSymbol_HEADER
	} ParserSymbol_Generic_;

	ParserSymbolInfo ParserSymbol_info(ParserSymbol this) {
		auto const header = (const ParserSymbol_Generic_*)this.value;
		return header->info__;
	}

	Ptr ParserSymbol_data(ParserSymbol this) {
		return this.value;
	}

	ParserSymbol ParserSymbol_init(Ptr data, ParserSymbolInfo info) {
		auto const header = (ParserSymbol_Generic_*)data;
		header->info__ = info;
		return (ParserSymbol){ .value = data };
	}

#endif

ParserSymbolClass ParserSymbol_class(ParserSymbol this) {
	return FIELD_GET_CAST(ParserSymbolClass, ParserSymbol_info(this));
}

Fmt ParserSymbol_asFmt(ParserSymbol this);
AlcRes ParserSymbol_destroy(ParserSymbol this, Alc alc);
