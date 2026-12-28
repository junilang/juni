typedef struct {
	usize offset;
	u32 row;
	u32 col;
} SourcePos;

SinkRes SourcePos_fmt(const SourcePos *this, FmtSpec spec, Sink sink) {
	SinkRes_FWD(PRINT(sink, this->row,":",this->col));
	if (spec) {
		SinkRes_FWD(PRINT(sink, "@",this->offset));
	}
	return SinkRes_Ok;
}

IFmt_GENERATE(SourcePos, const SourcePos*);

typedef struct {
	SourcePos pos;
	usize length;
} SourceExtent;

SinkRes SourceExtent_fmt(const SourceExtent *this, FmtSpec spec, Sink sink) {
	SinkRes_FWD(SourcePos_fmt(&this->pos, spec, sink));
	return PRINT(sink, "+",this->length);
}

IFmt_GENERATE(SourceExtent, const SourceExtent*);

constexpr SourcePos SourcePos_zero = { .offset = 0, .row = 1, .col = 1 };

SourcePos SourcePos_advance(SourcePos pos, const u8 *it, const u8 *end) {
	pos.offset += (usize)(end - it);

	for (; it < end; it++) {
		const u8 c = *it;
		if (c == 10) { // line feed
			pos.col = 1;
			pos.row++;
		} else if (
			c == 9 || 					// horizontal tab
			(c >= 32 && c < 127) || // printable ascii
			c >= 192 					// lead utf8 byte
		) {
			pos.col++;
		}
	}

	return pos;
}
