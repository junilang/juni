#if ParserSymbol_PTRTAG
	[[nodiscard]]
	SinkRes ParserSymbol_Subr_fmt(Ptr this, FmtSpec spec, Sink sink) {
		return PRINT(sink, "ParserSymbol_Subr(",this,")");
	}

	IFmt_GENERATE(ParserSymbol_Subr, Ptr);

	[[nodiscard]]
	AlcRes ParserSymbol_Subr_destroy(Ptr this, Alc alc) {
		return AlcRes_Ok;
	}

	[[nodiscard]]
	AlcRes ParserSymbol_Subr_create(Alc alc, ParserSubr subr, ParserSymbol *out_this) {
		*out_this = ParserSymbol_init((Ptr)subr, FIELD(ParserSymbolClass, Subr));
		return AlcRes_Ok;
	}

	ParserSubr ParserSymbol_Subr_value(ConstPtr vthis) {
		return (ParserSubr)vthis;
	}

#else
	#error "TODO"

	typedef struct {
		ParserSymbol_HEADER
		ParserSubr subr;
	} ParserSymbol_Subr;

	[[nodiscard]]
	SinkRes ParserSymbol_Subr_fmt(const ParserSymbol_Subr *this, FmtSpec spec, Sink sink) {
		return PRINT(sink, "ParserSymbol_Subr(",(Ptr)this->subr,")");
	}

	IFmt_GENERATE(ParserSymbol_Subr, const ParserSymbol_Subr*);

	[[nodiscard]]
	AlcRes ParserSymbol_Subr_destroy(ParserSymbol_Subr *this, Alc alc) {
		return Alc_delete(alc, this);
	}

	[[nodiscard]]
	AlcRes ParserSymbol_Subr_create(Alc alc, ParserSubr subr, ParserSymbol *out_this) {
		ParserSymbol_Subr *this = AlcPtr_FWDRES(Alc_NEW(alc, ParserSymbol_Subr));
		this->subr = subr;

		*out_this = ParserSymbol_init(this, FIELD(ParserSymbolClass, Subr));
		return AlcRes_Ok;
	}

#endif
