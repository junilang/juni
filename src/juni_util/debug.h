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

	constexpr bool PDBG_insidefunc = false;
	constexpr bool PDBG_disabled = false;

	#define PDBG_INIT t_PDBG_sink = (PDBG_SINK)

	#define PDBG_DISABLE constexpr bool PDBG_disabled = true

	#define PDBG_(...) __VA_OPT__(if (!PDBG_disabled) PRINTA(t_PDBG_sink, __VA_ARGS__))
	#define PDBG(...) __VA_OPT__(PDBG_(PDBG_INDENT, __VA_ARGS__, "\n"))
	#define PDBG_BEGIN(...) PDBG_(PDBG_INDENT __VA_OPT__(, __VA_ARGS__))
	#define PDBG_END(...) PDBG_(__VA_OPT__(__VA_ARGS__,) "\n")
	#define PDBG_PUSH(...) { __VA_OPT__(PDBG(__VA_ARGS__)); t_PDBG_depth++; }
	#define PDBG_POP(...) { t_PDBG_depth--; __VA_OPT__(PDBG(__VA_ARGS__)); }

	#define PDBG_ENTER(...) \
		[[maybe_unused]] constexpr bool PDBG_insidefunc = true; \
		PDBG_PUSH("> ", __func__ __VA_OPT__(, ": ", __VA_ARGS__))


	#define PDBG_EXIT_SILENT(...)	 PDBG_POP(__VA_OPT__("< ", __func__, ": ", __VA_ARGS__))
	#define PDBG_EXIT_LOUD(...) PDBG_POP("< ", __func__ __VA_OPT__(, ": ", __VA_ARGS__))

	#ifndef PDBG_EXIT
		#define PDBG_EXIT PDBG_EXIT_SILENT
	#endif

	#define PDBG_RETURN(value, ...) { \
		auto const retval__ = (value); \
		if (PDBG_insidefunc) { \
			PDBG_EXIT(__VA_ARGS__); \
		} else { \
			__VA_OPT__(PDBG("< ", __func__, ": ", __VA_ARGS__)); \
		} \
		return retval__; \
	}

	#if !PDBG_NO_RETURN_OVERLOAD
		#ifdef RETURN
			#undef RETURN
		#endif

		#define RETURN PDBG_RETURN
	#endif

#else
	#define PDBG_INIT
	#define PDBG_DISABLE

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
