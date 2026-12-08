#ifndef Type_PTRTAG
	#define Type_PTRTAG PTRTAG
#endif

#ifndef Type_SAFE
	#define Type_SAFE BUILD_SAFE
#endif

#ifndef Type_VALIDATE_SC
	#define Type_VALIDATE_SC Type_SAFE
#endif

#include "TypePtr.h"
#include "TypeHash.h"
#include "TypeAttrib.h"

typedef STRUCTDECL(Type);
typedef struct {
	void (*asFmt)(TypePtr this, Fmt *out_fmt);
	AlcRes (*copy)(TypePtr this, IARG(Alc, alc), Type *out_copy);
	AlcRes (*destroy)(TypePtr this, IARG(Alc, alc));
	TypeHash (*hash)(TypePtr this, TypeHash base);
	TypeAttrib (*attrib)(TypePtr this, TypeAttrib base, bool mod);
	void (*info)(TypePtr this, const Arch *arch, TypeInfo *io_info, bool mod);
	bool (*equal)(TypePtr this, TypePtr other);
	bool (*match)(TypePtr this, IARG(Type, other), bool from);
} IType;

#if Type_PTRTAG
	struct Type {
		union {
			Ptr value;
			usize raw_value;
		};
	};

	#ifndef IType_SLOTS
		#define IType_SLOTS 16
	#endif

	constexpr auto IType_slots = IType_SLOTS;

	enum {
		IType_NullType_ID,
		IType_UnionType_ID,
		IType_PrimitiveType_ID,
		IType_QualifierType_ID,
		IType_PointerType_ID,
		IType_ControlType_ID,
		IType_reserved
	};

	typedef utag TypeId;

	IFACEDB(IType, TypeId, IType_slots, IType_reserved);

	TypePtr Type_this(Type this) {
		return ptrstrip(this.value);
	}

	Ptr Type_data(Type this) {
		return TypePtr_ptr(Type_this(this));
	}

	usize Type_enum(Type this) {
		return TypePtr_enum(Type_this(this));
	}

	TypeId Type_id(Type this) {
		return ptrread(this.value);
	}

	const IType *Type_iface(Type this) {
		return IFACEDB_GET(IType, Type_id(this));
	}

	TypeSc Type_sc(Type vthis) {
		return TypePtr_sc(Type_this(vthis));
	}

	Type Type_setsc_(Type vthis, TypeSc sc) {
		auto const id = Type_id(vthis);
		auto const this = Type_this(vthis);

		return (Type) {
			.value = ptrtag(TypePtr_fromptr(TypePtr_ptr(this), sc), id)
		};
	}

	#define CONSTEXPR_Type_upcastenum(N, V) \
		{.raw_value=CONSTEXPR_ptrtag(CONSTEXPR_TypePtr_fromenum(V, TypeSc_Enum), IType_##N##_ID)}

	#define CONSTEXPR_Type_upcast(N, V) \
		{.raw_value=CONSTEXPR_ptrtag(CONSTEXPR_TypePtr_fromptr(V, TypeSc_Const), IType_##N##_ID)}

#else
	struct Type {
		TypePtr this;
		const IType *iface;
	};

	typedef usize TypeId;

	TypePtr Type_this(Type this) {
		return this.this;
	}

	const IType *Type_iface(Type this) {
		return this.iface;
	}

	TypeId Type_id(Type this) {
		return (TypeId)Type_iface(this);
	}

	Type Type_setsc_(Type vthis, TypeSc sc) {
		auto const iface = Type_iface(vthis);
		auto const this = Type_this(vthis);

		return (Type) {
			.this = TypePtr_fromptr(TypePtr_ptr(this), sc),
			.iface = iface
		};
	}

	#define CONSTEXPR_Type_upcastenum(N, V) \
		{.this=(Ptr)(usize)CONSTEXPR_TypePtr_fromenum(V, TypeSc_Enum), .iface=&IType_##N}

	#define CONSTEXPR_Type_upcast(N, V) \
		{.this=(Ptr)(usize)CONSTEXPR_TypePtr_fromptr(V, TypeSc_Const), .iface=&IType_##N}

#endif

Type Type_const(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
			return this;

		case TypeSc_Copy:
		case TypeSc_Clone:
		case TypeSc_Move:
			return Type_setsc_(this, TypeSc_Const);

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

bool Type_isconst(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
			return true;

		case TypeSc_Copy:
		case TypeSc_Clone:
		case TypeSc_Move:
			return false;

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

Type Type_move(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
		case TypeSc_Move:
			return this;

		case TypeSc_Copy:
		case TypeSc_Clone:
			return Type_setsc_(this, TypeSc_Move);

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

bool Type_ismove(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
		case TypeSc_Copy:
		case TypeSc_Clone:
			return false;

		case TypeSc_Move:
			return true;

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

Type Type_clone(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Clone:
			return this;

		case TypeSc_Const:
		case TypeSc_Copy:
		case TypeSc_Move:
			return Type_setsc_(this, TypeSc_Clone);

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

bool Type_isclone(Type this) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
		case TypeSc_Copy:
		case TypeSc_Move:
			return false;

		case TypeSc_Clone:
			return true;

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}


AlcRes Type_copy(Type this, Alc alc, Type *out_copy) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
		case TypeSc_Move:
			*out_copy = this;
			return AlcRes_Ok;

		case TypeSc_Copy:
		case TypeSc_Clone:
			return Type_iface(this)->copy(Type_this(this), IPASS(Alc, alc), out_copy);

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

AlcRes Type_destroy(Type this, Alc alc) {
	switch (Type_sc(this)) {
		case TypeSc_Enum:
		case TypeSc_Const:
			return AlcRes_Ok;
		case TypeSc_Copy:
		case TypeSc_Clone:
		case TypeSc_Move:
			return Type_iface(this)->destroy(Type_this(this), IPASS(Alc, alc));

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

Fmt Type_asFmt(Type this) {
	Fmt result;
	Type_iface(this)->asFmt(Type_this(this), &result);
	return result;
}

TypeHash Type_hash(Type this, TypeHash base) {
	auto const thisp = Type_this(this);
	auto const id = Type_id(this);
	base = Type_HASH(base, id);

	switch (Type_sc(this)) {
		case TypeSc_Enum:
			return Type_HASH(base, (usize)thisp);

		case TypeSc_Const:
		case TypeSc_Copy:
		case TypeSc_Clone:
		case TypeSc_Move:
			return Type_iface(this)->hash(thisp, base);

		default:
			UNREACHABLE(Type_VALIDATE_SC);
	}
}

bool Type_equal(Type this, Type other) {
	if (Type_id(this) != Type_id(other))
		return false;

	auto const thisp = Type_this(this);
	auto const otherp = Type_this(other);

	if (TypePtr_ptr(thisp) == TypePtr_ptr(otherp))
		return true;

	return Type_iface(this)->equal(thisp, otherp);
}

bool Type_matchto(Type this, Type other) {
	return Type_iface(this)->match(Type_this(this), IPASS(Type, other), false);
}

bool Type_matchfrom(Type this, Type other) {
	return Type_iface(this)->match(Type_this(this), IPASS(Type, other), true);
}

void Type_info(Type this, const Arch *arch, TypeInfo *out_info) {
	Type_iface(this)->info(Type_this(this), arch, out_info, false);
}

void Type_modinfo(Type this, const Arch *arch, TypeInfo *io_info) {
	Type_iface(this)->info(Type_this(this), arch, io_info, true);
}

TypeAttrib Type_attrib(Type this) {
	return Type_iface(this)->attrib(Type_this(this), 0, false);
}

TypeAttrib Type_modattrib(Type this, TypeAttrib base) {
	return Type_iface(this)->attrib(Type_this(this), base, true);
}

bool Type_isqualifier(Type this) {
	return Type_iface(this)->attrib(Type_this(this), 0, false) & FLAG(TypeAttrib_Qualifier);
}

AlcRes Type_destroyarray(Alc alc, Type *arr, usize arr_size) {
	auto const end = arr + arr_size;
	for (; arr < end; arr++) {
		auto const res = Type_destroy(*arr, alc);
		if (res) return res;
	}

	return AlcRes_Ok;
}
