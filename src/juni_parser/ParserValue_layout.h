#define ParserValue_STRUCT_FIELD_Alc Alc alc;
#define ParserValue_STRUCT_FIELD_Rc Rc rc;
#define ParserValue_STRUCT_FIELD_Extent ParserValueExtent extent;

#define ParserValue_STRUCT_LAYOUT_Alc \
	ParserValue_STRUCT_FIELD_Alc

#define ParserValue_STRUCT_LAYOUT_Rc \
	ParserValue_STRUCT_FIELD_Rc

#define ParserValue_STRUCT_LAYOUT_Extent \
	ParserValue_STRUCT_FIELD_Extent

#define ParserValue_STRUCT_LAYOUT_Alc_Rc \
	ParserValue_STRUCT_FIELD_Alc ParserValue_STRUCT_FIELD_Rc

#define ParserValue_STRUCT_LAYOUT_Alc_Extent \
	ParserValue_STRUCT_FIELD_Alc ParserValue_STRUCT_FIELD_Extent

#define ParserValue_STRUCT_LAYOUT_Rc_Extent \
	ParserValue_STRUCT_FIELD_Rc ParserValue_STRUCT_FIELD_Extent

#define ParserValue_STRUCT_LAYOUT_Alc_Rc_Extent \
	ParserValue_STRUCT_FIELD_Alc ParserValue_STRUCT_FIELD_Rc ParserValue_STRUCT_FIELD_Extent

#define ParserValue_STRUCT_LAYOUT_3(F1, F2, F3) ParserValue_STRUCT_LAYOUT_##F1##_##F2##_##F3

#define ParserValue_STRUCT_LAYOUT_2_NEXT(...) ParserValue_STRUCT_LAYOUT_3(__VA_ARGS__)
#define ParserValue_STRUCT_LAYOUT_2_(F1, F2) ParserValue_STRUCT_LAYOUT_##F1##_##F2
#define ParserValue_STRUCT_LAYOUT_2(F1, F2, ...) \
	ParserValue_STRUCT_LAYOUT_2_##__VA_OPT__(NEXT)(F1, F2 __VA_OPT__(,__VA_ARGS__))

#define ParserValue_STRUCT_LAYOUT_1_NEXT(...) ParserValue_STRUCT_LAYOUT_2(__VA_ARGS__)
#define ParserValue_STRUCT_LAYOUT_1_(F1) ParserValue_STRUCT_LAYOUT_##F1
#define ParserValue_STRUCT_LAYOUT_1(F1, ...) \
	ParserValue_STRUCT_LAYOUT_1_##__VA_OPT__(NEXT)(F1 __VA_OPT__(,__VA_ARGS__))

#define ParserValue_STRUCT(V, ...) \
	struct { __VA_OPT__(ParserValue_STRUCT_LAYOUT_1(__VA_ARGS__)) V value; }
