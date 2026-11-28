typedef u32 TypeSetSize;

typedef struct {
	Type type;
	TypeHash hash;
} TypeSetItem;

typedef struct {
	TypeSetItem *item;
} TypeSet;
