#ifndef ParserValue_PTRTAG
	#define ParserValue_PTRTAG PTRTAG
#endif

#define ParserValue_XS \
	None, Token, Subr, Inline, Type, Any,

ENUM_GENERATE(ParserValueClass, u8, ParserValue_XS);

typedef struct {
	union {
		Ptr value;
		usize raw_value;
	};
} ParserValue;

constexpr ualign ParserValue_memberalign = _Alignof(usize);

#if ParserValue_PTRTAG
	typedef utag ParserValueInfo;
	constexpr auto ParserValueInfo_width = utag_width;
#else
	typedef u16 ParserValueInfo;
	constexpr auto ParserValueInfo_width = 16;
#endif

enum {
	FIELD_DEF(ParserValueClass, ENUM_WIDTH(ParserValueClass)),
	FLAGS_DEF(ParserValueMembers, Alc, Rc, Extent, Source),
	FIELD_DEF_UNTIL(ParserValueMetadata, ParserValueInfo_width)
};

constexpr auto ParserValueMetadata_width = FIELD_WIDTH(ParserValueMetadata);
constexpr ParserValueInfo ParserValueMetadata_max = FIELD_MAX(ParserValueMetadata);


#if ParserValue_PTRTAG
	ParserValueInfo ParserValue_info(ParserValue this) {
		return ptrread(this.value);
	}

	Ptr ParserValue_data(ParserValue this) {
		return ptrstrip(this.value);
	}

	ParserValue ParserValue_init(Ptr data, ParserValueInfo info) {
		return (ParserValue) { .value = ptrtag(data, info) };
	}

	constexpr usize ParserValue_baseoffset = 0;
#else
	ParserValueInfo ParserValue_info(ParserValue this) {
		return *(ParserValueInfo*)this.value;
	}

	Ptr ParserValue_data(ParserValue this) {
		return this.value;
	}

	ParserValue ParserValue_init(Ptr data, ParserValueInfo info) {
		*(ParserValueInfo*)data = info;
		return (ParserValue) { .value = data };
	}

	constexpr usize ParserValue_baseoffset = ParserValue_memberalign;

#endif

ParserValueClass ParserValue_class(ParserValue this) {
	return FIELD_GET(ParserValueClass, ParserValue_info(this));
}

ParserValueInfo ParserValue_metadata(ParserValue this) {
	return FIELD_GET(ParserValueMetadata, ParserValue_info(this));
}

usize ParserValue_alcoffset_(ParserValueInfo this) {
	return ParserValue_baseoffset;
}

usize ParserValue_rcoffset_(ParserValueInfo this) {
	return ParserValue_baseoffset +
		((this & FLAG(ParserValueMembers_Alc)) ? sizeof(Alc) : 0)
	;
}

usize ParserValue_extentoffset_(ParserValueInfo this) {
	return ParserValue_baseoffset +
		((this & FLAG(ParserValueMembers_Alc)) ? sizeof(Alc) : 0) +
		((this & FLAG(ParserValueMembers_Rc)) ? sizeof(Rc) : 0)
	;
}

usize ParserValue_sourceoffset_(ParserValueInfo this) {
	return ParserValue_baseoffset +
		((this & FLAG(ParserValueMembers_Alc)) ? sizeof(Alc) : 0) +
		((this & FLAG(ParserValueMembers_Rc)) ? sizeof(Rc) : 0) +
		((this & FLAG(ParserValueMembers_Extent)) ? sizeof(SourceExtent) : 0)
	;
}

usize ParserValue_valueoffset_(ParserValueInfo this) {
	return ParserValue_baseoffset +
		((this & FLAG(ParserValueMembers_Alc)) ? sizeof(Alc) : 0) +
		((this & FLAG(ParserValueMembers_Rc)) ? sizeof(Rc) : 0) +
		((this & FLAG(ParserValueMembers_Extent)) ? sizeof(SourceExtent) : 0) +
		((this & FLAG(ParserValueMembers_Source)) ? sizeof(SourceRef) : 0)
	;
}

bool ParserValue_alc(ParserValue this, Alc *out_alc) {
	auto const info = ParserValue_info(this);
	if (!(info & FLAG(ParserValueMembers_Alc)))
		return false;

	auto const data = ParserValue_data(this);
	auto const offset = ParserValue_alcoffset_(info);

	*out_alc = *(Alc*)((usize)data + offset);
	return true;
}

bool ParserValue_rc(ParserValue this, Rc *out_rc) {
	auto const info = ParserValue_info(this);
	if (!(info & FLAG(ParserValueMembers_Rc)))
		return false;

	auto const data = ParserValue_data(this);
	auto const offset = ParserValue_rcoffset_(info);

	*out_rc = Rc_weak(*(Rc*)((usize)data + offset));
	return true;
}

const SourceExtent *ParserValue_extent(ParserValue this) {
	auto const info = ParserValue_info(this);
	if (!(info & FLAG(ParserValueMembers_Extent)))
		return nullptr;

	auto const data = ParserValue_data(this);
	auto const offset = ParserValue_rcoffset_(info);

	return (const SourceExtent*)((usize)data + offset);
}

bool ParserValue_source(ParserValue this, SourceRef *out_src) {
	auto const info = ParserValue_info(this);
	if (!(info & FLAG(ParserValueMembers_Source)))
		return false;

	auto const data = ParserValue_data(this);
	auto const offset = ParserValue_rcoffset_(info);

	*out_src = SourceRef_weak(*(SourceRef*)((usize)data + offset));
	return true;
}

ConstPtr ParserValue_value(ParserValue this) {
	auto const info = ParserValue_info(this);
	auto const data = ParserValue_data(this);
	auto const offset = ParserValue_valueoffset_(info);

	return (ConstPtr)((usize)data + offset);
}

#include "ParserValue_layout.h"
