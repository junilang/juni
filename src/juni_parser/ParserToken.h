#define ParserToken_XS \
	ParenOpen, ParenClose, \
	BraceOpen, BraceClose, \
	BracketOpen, BracketClose, \
	Newline

ENUM_GENERATE(ParserToken, u8, ParserToken_XS);
