#ifndef VirtualArch_SAFE
	#define VirtualArch_SAFE BUILD_SAFE
#endif

constexpr auto VirtualArch_minalign = _Alignof(uchar);

#if CPU_LE
	constexpr auto VirtualArch_endian = ArchEndian_Little;
#elif CPU_BE
	constexpr auto VirtualArch_endian = ArchEndian_Big;
#else
	#error "Cannot detect endianness"
#endif

void VirtualArch_TypeInfo_null(TypeInfo *io) {
	io->align = VirtualArch_minalign;
	io->size = 0;
}

void VirtualArch_TypeInfo_align(TypeInfo *io) {
	#if VirtualArch_SAFE
		if (usize_chkdalign(io->size, io->align, &io->size))
			PANIC("alignment overflow");
	#else
		io->size = usize_align(io->size, io->align);
	#endif
}

TypeOffset VirtualArch_TypeInfo_append(TypeInfo *io, const TypeInfo *src) {
	auto const align = src->align;

	#if VirtualArch_SAFE
		TypeOffset offset;
	 	if (usize_chkdalign(io->size, align, &offset))
			PANIC("alignment overflow");
	#else
		TypeOffset const offset = usize_align(io->size, align);
	#endif

	if (align > io->align)
		io->align = align;

	io->size = offset + src->size;

	return offset;
}

void VirtualArch_TypeInfo_union(TypeInfo *io, const TypeInfo *src) {
	auto const align = src->align;
	if (align > io->align)
		io->align = align;

	auto const size = src->size;
	if (size > io->size)
		io->size = size;
}

const Arch VirtualArch_ = {
	.type = ArchType_Virtual,
	.endian = VirtualArch_endian,
	.minalign = VirtualArch_minalign,
	.byte_width = ubyte_width,
	.word_width = uword_width,

	.word_size = sizeof(uword),
	.word_align = _Alignof(uword),

	.dataptr_size = sizeof(void*),
	.dataptr_align = _Alignof(void*),

	.funcptr_size = sizeof(void(*)(void)),
	.funcptr_align = _Alignof(void(*)(void)),

	.TypeInfo_null = &VirtualArch_TypeInfo_null,
	.TypeInfo_align = &VirtualArch_TypeInfo_align,
	.TypeInfo_append = &VirtualArch_TypeInfo_append,
	.TypeInfo_union = &VirtualArch_TypeInfo_union,
};

auto const VirtualArch = &VirtualArch_;
