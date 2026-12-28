typedef struct {
	Sink log;
	Alc alc;
} ParserContext;

#define Parser_IO_COMMON \
	SourcePos src_pos; \
	const SourceData *src; \
	Trie symdb;

typedef struct {
	Parser_IO_COMMON
} ParserCommonIO;

typedef struct {
	Parser_IO_COMMON

	ParserSymbol invoke_sym;
	usize invoke_offset;
} ParserSubrIO;

typedef ParserRes (*ParserSubr)(ParserContext *ctx, ParserSubrIO *io);

[[nodiscard]]
ParserRes Parser_entry(ParserContext *ctx, ParserSubrIO *io);
