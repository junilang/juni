#define ParserToken_XS \
	ParenOpen, ParenClose, \
	BraceOpen, BraceClose, \
	BracketOpen, BracketClose

ENUM_GENERATE(ParserToken, u8, ParserToken_XS);
