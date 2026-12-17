typedef struct {
	Sink log;
	Alc alc;
} ParserContext;

typedef struct {
	SourcePos src_pos;
	const SourceData *src;

	ParserSymbol invoke_sym;
	usize invoke_offset;

	Trie symdb;
} ParserSubrIO;

typedef ParserRes (*ParserSubr)(ParserContext *ctx, ParserSubrIO *io);

[[nodiscard]]
ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io);
