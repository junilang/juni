#define ParserRes_Internal_XS \
	Ok, Accept, Reject

ENUM_GENERATE_NTD(ParserRes_Internal, u8,ParserRes_Internal_XS)

typedef u8 ParserRes_Origin;
ENUM_GENERATE_NTD(ParserRes_Origin, ParserRes_Origin,
	Unknown,
	Aux
)

#define ParserRes_Origin_AUX ParserRes_Origin_Aux

typedef u8 ParserRes_Class;
ENUM_GENERATE_NTD(ParserRes_Class, ParserRes_Class,
	Internal,
	AlcRes,
	Unknown,
	Aux
)

#define ParserRes_Class_AUX ParserRes_Class_Aux

typedef u16 ParserRes_Code;

typedef u32 ParserRes; enum {
	FIELD_DEF(ParserRes_Code, 16),
	FIELD_DEF(ParserRes_Class, 8),
	FIELD_DEF(ParserRes_Origin, 8),
	ParserRes_width
};

static_assert(ParserRes_width <= 32);

constexpr auto ParserRes_Code_width = FIELD_WIDTH(ParserRes_Code);
constexpr auto ParserRes_Code_max = FIELD_MAX(ParserRes_Code);

constexpr auto ParserRes_Class_width = FIELD_WIDTH(ParserRes_Class);
constexpr auto ParserRes_Class_max = FIELD_MAX(ParserRes_Class);

constexpr auto ParserRes_Origin_width = FIELD_WIDTH(ParserRes_Origin);
constexpr auto ParserRes_Origin_max = FIELD_MAX(ParserRes_Origin);

#define X(N) \
	constexpr ParserRes ParserRes_##N = \
		FIELD(ParserRes_Class, Internal) | \
		FIELD_SET(ParserRes_Code, ParserRes_Internal_##N) \
	;

	XIFY(ParserRes_Internal_XS)

#undef X

constexpr auto ParserRes_Continue = ParserRes_Ok;

constexpr ParserRes ParserRes_Err =
	FIELD(ParserRes_Class, Unknown) | FIELD_SET(ParserRes_Code, 1)
;

ParserRes_Origin ParserRes_origin(ParserRes res) {
	return FIELD_GET_CAST(ParserRes_Origin, res);
}

ParserRes_Class ParserRes_class(ParserRes res) {
	return FIELD_GET_CAST(ParserRes_Class, res);
}

ParserRes_Code ParserRes_code(ParserRes res) {
	return FIELD_GET_CAST(ParserRes_Code, res);
}

ParserRes ParserRes_strip(ParserRes res) {
	return res & FIELD_MASK(ParserRes_Origin);
}

bool ParserRes_isbad(ParserRes res) {
	if (ParserRes_class(res) != ParserRes_Class_Internal)
		return true;

	switch (ParserRes_code(res)) {
		case ParserRes_Internal_Accept:
		case ParserRes_Internal_Reject:
		case ParserRes_Internal_Ok:
			return false;

		default:
	}

	return true;
}

[[noreturn, gnu::noinline]]
void ParserRes_panic_(ParserRes res, PANIC_ARGS) {
	// TODO
	String msg[] = {
		String_INIT(func_name),
		String_INIT(header)
	};
	panic_msg_(msg, _Countof(msg));
}

void ParserRes_assert_(ParserRes res, PANIC_ARGS) {
	if (res) ParserRes_panic_(res, PANIC_ARGS_FWD);
}

#define ParserRes_PANIC(res) PANIC_RES(ParserRes, res)
#define ParserRes_ASSERT(res) ASSERT_RES(ParserRes, res)

#define ParserRes_FWD(res) ({ \
	ParserRes const res__ = (res); \
	if (res__) RETURN(res__); \
})

#define ParserRes_FWD_AlcRes(res) ({ \
	AlcRes const res__ = (res); \
	if (res__) { \
		ParserRes const pres__ = \
			FIELD_SET(ParserRes_Code, res__) | \
			FIELD_SET(ParserRes_Origin, res_origin) | \
			FIELD(ParserRes_Class, AlcRes) \
		; \
		RETURN(pres__); \
	} \
})

#define ParserRes_FWD_AlcPtr(ptr) ({ \
	AlcPtr const res_ptr__ = (ptr); \
	auto const res__ = AlcPtr_getres(res_ptr__); \
	if (res__) { \
		ParserRes const pres__ = \
			FIELD_SET(ParserRes_Code, res__) | \
			FIELD_SET(ParserRes_Origin, res_origin) | \
			FIELD(ParserRes_Class, AlcRes) \
		; \
		RETURN(pres__); \
	} \
	(Ptr)res_ptr__; \
})
