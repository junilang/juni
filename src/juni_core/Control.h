ENUM_GENERATE(ControlSignal, u8,
	None,
	Emit,
	Return,
	Throw,
	Break,
	Jump
)

typedef struct {
	void *target;
	ControlSignal signal;
} ControlDescriptor;
