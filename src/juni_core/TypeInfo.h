typedef usize TypeSize;
typedef usize TypeOffset;
typedef ualign TypeAlign;

typedef struct {
	TypeSize size;
	TypeAlign align;
} TypeInfo;

void TypeInfo_copy(TypeInfo *dst, const TypeInfo *src) {
	memcpy(dst, src, sizeof(TypeInfo));
}
