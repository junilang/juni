#if !JUNI_PARSER_INCLUDE
	#define JUNI_PARSER_INCLUDE true

	#include "SourcePos.h"
	#include "Source.h"

	#include "ParserRes.h"
	#include "ParserToken.h"
	#include "ParserSymbol.h"
	#include "ParserValue.h"

	#include "Parser.h"

	#include "symbols/Null.c"
	#include "symbols/Token.c"
	#include "symbols/Subr.c"
	#include "symbols/Type.c"

	#include "util/getsymbol.c"
	#include "ParserBranch.h"

	#include "ParserState.h"
	#include "ParserInline.h"
	#include "inlines/whitespace.c"
	#include "symbols/Inline.c"
	#include "util/dispatch.c"

	#include "states/Type.c"
	#include "states/None.c"

	#include "ParserState.c"

	#include "ParserSymbol.c"

	#include "Parser.c"

#endif
