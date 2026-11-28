ENUM_GENERATE(ArchType, u8,
	Virtual, X64
)

ENUM_GENERATE(ArchEndian, u8,
	Little, Big
)

typedef struct {
	void (*TypeInfo_null)(TypeInfo *io);
	void (*TypeInfo_align)(TypeInfo *io);
	void (*TypeInfo_union)(TypeInfo *io, const TypeInfo *src);
	TypeOffset (*TypeInfo_append)(TypeInfo *io, const TypeInfo *src);

	ArchType type;
	ArchEndian endian;

	u8 minalign;
	u8 byte_width;

	u8 word_width;
	u8 word_size;
	u8 word_align;

	u8 dataptr_size;
	u8 dataptr_align;

	u8 funcptr_size;
	u8 funcptr_align;
} Arch;

void TypeInfo_null(const Arch *arch, TypeInfo *io) {
	arch->TypeInfo_null(io);
}

void TypeInfo_align(const Arch *arch, TypeInfo *io) {
	arch->TypeInfo_align(io);
}

void TypeInfo_union(const Arch *arch, TypeInfo *io, const TypeInfo *src) {
	arch->TypeInfo_union(io, src);
}

void TypeInfo_append(const Arch *arch, TypeInfo *io, const TypeInfo *src) {
	arch->TypeInfo_append(io, src);
}
