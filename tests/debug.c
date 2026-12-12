void ZZexamplefunc() {
	PDBG_ENTER("call");

	PDBG("debug text");

	PDBG_EXIT("return");
}

TEST(ZZ) {
	PDBG_ENTER("hello");

	PDBG("calling func 1");
	ZZexamplefunc();
	PDBG("calling func 2");
	ZZexamplefunc();
	PDBG("calling func 3");
	ZZexamplefunc();
	PDBG("calling func 4");
	ZZexamplefunc();

	PDBG_EXIT("bye");
	return 0;
}
