#ifndef ParserOption_PTRTAG
	#define ParserOption_PTRTAG PTRTAG
#endif

#define ParserOption_XS \
	None, Type

ENUM_GENERATE(ParserOptionClass, u8, ParserOption_XS)

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} ParserOption;

#if ParserOption_PTRTAG
	#define ParserOption_HEADER

	ParserOptionClass ParserOption_class(ParserOption this) {
		return (ParserOptionClass)ptrread(this.value);
	}

	Ptr ParserOption_data(ParserOption this) {
		return ptrstrip(this.value);
	}

	ParserOption ParserOption_init(Ptr this, ParserOptionClass class) {
		return (ParserOption){ .value = ptrtag(this, class) };
	}

#else
	#define ParserOption_HEADER \
		ParserOptionClass class__;

	ParserOptionClass ParserOption_class(ParserOption this) {
		return *(ParserOptionClass*)this.value;
	}

	Ptr ParserOption_data(ParserOption this) {
		return this.value;
	}

	ParserOption ParserOption_init(Ptr this, ParserOptionClass class) {
		*(ParserOptionClass*)this = class;
		return (ParserOption){ .value = this };
	}

#endif
