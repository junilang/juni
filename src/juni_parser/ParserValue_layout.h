#include "ParserValue_layout.gen.h"

#define ParserValue_STRUCT(V, ...) \
	struct { \
		__VA_OPT__(ParserValue_LAYOUT_1(__VA_ARGS__)) \
		_Alignas(ParserValue_memberalign) V value; \
	}
