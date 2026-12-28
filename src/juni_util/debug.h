#ifndef PDBG_ENABLE
	#define PDBG_ENABLE BUILD_DEBUG
#endif

#if PDBG_ENABLE
	#ifndef PDBG_SINK
		#define PDBG_SINK Stderr
	#endif

	#ifndef PDBG_INDENT_TABS
		#define PDBG_INDENT_TABS false
	#endif

	#if PDBG_INDENT_TABS
		#define PDBG_INDENT ((String){ .data= chars_htab, .size = t_PDBG_depth })

	#else
		#ifndef PDBG_INDENT_WIDTH
			#define PDBG_INDENT_WIDTH 3
		#endif

		#define PDBG_INDENT ((String){ .data= chars_spc, .size = t_PDBG_depth * (PDBG_INDENT_WIDTH) })
	#endif

	_Thread_local Sink t_PDBG_sink;
	_Thread_local uint t_PDBG_depth = 0;

	#define PDBG_INIT t_PDBG_sink = (PDBG_SINK)

	#define PDBG_(...) __VA_OPT__(PRINTA(t_PDBG_sink, __VA_ARGS__))
	#define PDBG(...) __VA_OPT__(PDBG_(PDBG_INDENT, __VA_ARGS__, "\n"))
	#define PDBG_BEGIN(...) PDBG_(PDBG_INDENT __VA_OPT__(, __VA_ARGS__))
	#define PDBG_END(...) PDBG_(__VA_OPT__(__VA_ARGS__,) "\n")
	#define PDBG_PUSH(...) { __VA_OPT__(PDBG(__VA_ARGS__)); t_PDBG_depth++; }
	#define PDBG_POP(...) { t_PDBG_depth--; __VA_OPT__(PDBG(__VA_ARGS__)); }
	#define PDBG_ENTER(...) PDBG_PUSH("-> ", __func__ __VA_OPT__(, ": ", __VA_ARGS__))
	#define PDBG_EXIT(...) PDBG_POP("<- ", __func__ __VA_OPT__(, ": ", __VA_ARGS__))
	#define PDBG_RETURN(value, ...) { \
		auto const retval__ = (value); \
		PDBG_EXIT(__VA_ARGS__); \
		return retval__; \
	}


#else
	#define PDBG_INIT

	#define PDBG_(...)
	#define PDBG(...)
	#define PDBG_BEGIN(...)
	#define PDBG_END(...)
	#define PDBG_PUSH(...)
	#define PDBG_POP(...)
	#define PDBG_ENTER(...)
	#define PDBG_EXIT(...)
	#define PDBG_RETURN(value, ...) return (value)

#endif
