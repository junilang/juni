AlcRes IType_destroy_stub_(TypePtr this, IARG(Alc, alc)) {
	UNREACHABLE(Type_SAFE);
}

AlcRes IType_copy_stub_(TypePtr this, IARG(Alc, alc), Type *out_copy) {
	UNREACHABLE(Type_SAFE);
}

TypeHash IType_hash_stub_(TypePtr this, TypeHash base) {
	UNREACHABLE(Type_SAFE);
}

bool IType_equal_stub_(TypePtr this, TypePtr other) {
	UNREACHABLE(Type_SAFE);
}

#define IType_GENERATE_COMMON_METHODS(N) \
	void IType_##N##_asFmt(TypePtr this, Fmt *out_fmt) { \
		*out_fmt = N##_asTypeFmt(this); \
	} \
	bool IType_##N##_match(TypePtr this, IARG(Type, other), bool from) { \
		if (from) return N##_matchfrom(this, IWRAP(Type, other)); \
		else return N##_matchto(this, IWRAP(Type, other)); \
	} \
	void IType_##N##_info(TypePtr this, const Arch *arch, TypeInfo *io_info, bool mod) { \
		if (mod) N##_modinfo(this, arch, io_info); \
		else N##_info(this, arch, io_info); \
	} \
	TypeAttrib IType_##N##_attrib(TypePtr this, TypeAttrib base, bool mod) { \
		if (mod) return N##_modattrib(this, base); \
		else return N##_attrib(this); \
	}

#define IType_GENERATE_METHODS(N) \
	IType_GENERATE_COMMON_METHODS(N) \
	AlcRes IType_##N##_destroy(TypePtr this, IARG(Alc, alc)) { \
		return N##_destroy(this, IWRAP(Alc, alc)); \
	} \
	AlcRes IType_##N##_copy(TypePtr this, IARG(Alc, alc), Type *out_copy) { \
		return N##_copy(this, IWRAP(Alc, alc), out_copy); \
	} \
	TypeHash IType_##N##_hash(TypePtr this, TypeHash base) { \
		return N##_hash(this, base); \
	} \
	bool IType_##N##_equal(TypePtr this, TypePtr other) { \
		return N##_equal(this, other); \
	}

#define IType_GENERATE_ENUM_METHODS(N) \
	IType_GENERATE_COMMON_METHODS(N)

#define IType_GENERATE_INTERFACE(N) \
	const IType IType_##N = { \
		.asFmt = &IType_##N##_asFmt, \
		.copy = &IType_##N##_copy, \
		.destroy = &IType_##N##_destroy, \
		.hash = &IType_##N##_hash, \
		.equal = &IType_##N##_equal, \
		.match = &IType_##N##_match, \
		.info = &IType_##N##_info, \
		.attrib = &IType_##N##_attrib, \
	};

#define IType_GENERATE_ENUM_INTERFACE(N) \
	const IType IType_##N = { \
		.asFmt = &IType_##N##_asFmt, \
		.copy = &IType_copy_stub_, \
		.destroy = &IType_destroy_stub_, \
		.hash = &IType_hash_stub_, \
		.equal = &IType_equal_stub_, \
		.match = &IType_##N##_match, \
		.info = &IType_##N##_info, \
		.attrib = &IType_##N##_attrib, \
	};

#define IType_DECLARE(N, T) \
	Type N##_asType(T this); \
	bool N##_is(Type this);

#if Type_PTRTAG
	#define IType_REGISTER(N) IFACEDB_REGISTER(IType, N)
	#define IType_REGISTER_KNOWN(N) IFACEDB_SET(IType, N)

	#define IType_GENERATE_UPCAST(N, P) \
		Type N##_asType(P this) { \
			return (Type){.value=ptrtag(TypePtr_fromptr(this, TypeSc_Copy), IType_##N##_ID)}; \
		}

	#define IType_GENERATE_ENUM_UPCAST(N, E) \
		Type N##_asType(E this) { \
			return (Type){.value=ptrtag(TypePtr_fromenum(this), IType_##N##_ID)}; \
		}

	#define IType_ID(N) IType_##N##_ID

#else
	#define IType_REGISTER(N)
	#define IType_REGISTER_KNOWN(N)

	#define IType_GENERATE_UPCAST(N, P) \
		Type N##_asType(P this) { \
			return (Type){.this=TypePtr_fromptr(this, TypeSc_Copy),.iface=&IType_##N}; \
		}

	#define IType_GENERATE_ENUM_UPCAST(N, E) \
		Type N##_asType(E this) { \
			return (Type){.value=TypePtr_fromenum(this),.iface=&IType_##N}; \
		}

	#define IType_ID(N) ((TypeId)&IType_##N)

#endif

#define IType_GENERATE_IS(N) \
	bool N##_is(Type this) { \
		return Type_id(this) == IType_ID(N); \
	}

#define IType_GENERATE_(N, P, REGISTER) \
	IType_GENERATE_METHODS(N) \
	IType_GENERATE_INTERFACE(N) \
	IType_GENERATE_UPCAST(N, P) \
	IType_GENERATE_IS(N) \
	REGISTER(N)

#define IType_GENERATE_ENUM_(N, E, REGISTER) \
	IType_GENERATE_ENUM_METHODS(N) \
	IType_GENERATE_ENUM_INTERFACE(N) \
	IType_GENERATE_ENUM_UPCAST(N, E) \
	IType_GENERATE_IS(N) \
	REGISTER(N)

#define IType_GENERATE(N, P) \
	IType_GENERATE_(N, P, IType_REGISTER)

#define IType_GENERATE_KNOWN(N, P) \
	IType_GENERATE_(N, P, IType_REGISTER_KNOWN)

#define IType_GENERATE_ENUM(N, E) \
	IType_GENERATE_ENUM_(N, E, IType_REGISTER)

#define IType_GENERATE_ENUM_KNOWN(N, E) \
	IType_GENERATE_ENUM_(N, E, IType_REGISTER_KNOWN)
