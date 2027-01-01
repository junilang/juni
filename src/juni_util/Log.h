typedef u32 LogOutputArgs; enum {
	FLAGS_DEF(LogOutput, Ansi)
};

#include "LogEntry.h"

typedef struct {
	Alc alc;
	Vec entries;
} Log;
