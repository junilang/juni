typedef struct {
} ILogEntry;

enum {
	ILogEntry_None_ID,
	ILogEntry_reserved
};

IFACEDB(ILogEntry, u8, 8, ILogEntry_reserved);

typedef struct {
	Alc alc;
	Vec entries;
} Log;
