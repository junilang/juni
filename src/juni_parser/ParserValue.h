#ifndef ParserValue_PTRTAG
	#define ParserValue_PTRTAG PTRTAG
#endif

#define ParserValue_XS \
	Any

ENUM_GENERATE(ParserValueClass, u8, ParserValue_XS);

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} ParserValue;

enum {
	FLAGS_DEF(ParserValue, Alc, Extent, Rc)
};
