typedef struct {
	ParserState_HEADER
} ParserState_Type;

ParserRes ParserState_Type_invoke(
	ParserState_Type *this, ParserContext *ctx,
	ParserBranch *branch, ParserStateIO *io
) {
	PDBG_ENTER();

	PDBG_EXIT();
	return ParserRes_Ok;
}
