#include <silver_os.h>
#include <silver_core.h>
#include <silver_data.h>
#include <silver_algo.h>
#include <silver_fs.h>

#undef UNREACHABLE_DEFAULT_GUARD
#define UNREACHABLE_DEFEAULT_GUARD BUILD_SAFE

#include "juni_util.h"
#include "juni_core.h"
#include "juni_parser.h"

#if BUILD_TESTING
	#include <silver_test.h>

	#define TEST_SUITE_BEGIN void juni_testsuite(SilverTestState *state) {
	#define TEST_RUN(test, name) SilverTest_run(state, String_from(name), &test##_entry);
	#define TEST_SUITE_END }
	#define TEST(name) int name##entry(SilverTestContext *ctx)

	#ifdef BUILD_TESTING_INCLUDE
		#include BUILD_TESTING_INCLUDE
	#else
		TEST_SUITE_BEGIN TEST_SUITE_END
	#endif

	int main(int argc, Str *argv, Str *envp) {
		PDBG_INIT;
		return SilverTest_entry(argc, argv, &juni_testsuite);
	}

#else
	int main(int argc, Str *argv, Str *envp) {
		PRINTBP(Stdout, "Hello Juni <3\n");
		return 0;
	}

#endif
