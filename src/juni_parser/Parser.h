typedef struct {
	Sink log;
	Alc alc;
} ParserContext;

typedef struct {
	SourcePos pos;
	const SourceData *src;
	Trie symdb;
} ParserSubrIO;

typedef ParserRes (*ParserSubr)(ParserContext *ctx, ParserSubrIO *io);

ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io);
