#ifndef _UNITTEST_H_INCLUDED
#define _UNITTEST_H_INCLUDED

#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <filesystem>
#include <iostream>
#include <source_location>
#include <utility>
#include <vector>

namespace mephisto {

class Unittest;
typedef void (*test_proc_t)(Unittest &);

/**
 * Simple Unittest framework allowing to:
 * - register Unittest& -> void procedures
 * - run these procedures
 * - running in each procedures assertions on the procedure local context
 *   storing the procedure file name and assertion line index
 */
class Unittest {
   public:
	Unittest();
	~Unittest();

	struct AssertContext {
		AssertContext(bool success);
		AssertContext(bool success, std::source_location sl);
		bool success;
		std::source_location sl;
	};

	struct TestContext {
		TestContext(const char *name, test_proc_t t);

		const char *testname;
		test_proc_t test;
		std::vector<AssertContext> asserts_context;
	};

	void add_test(const char *testname, test_proc_t t);

	void assert(bool expr, std::source_location sl = std::source_location::current());
	void assert_fail(bool expr, std::source_location sl = std::source_location::current());

	template <typename Exception, std::invocable<> Callable>
	void assert_catch(Callable &&expr, std::source_location sl = std::source_location::current()) {
		bool caught = false;
		try {
			std::forward<Callable>(expr)();
		} catch (const Exception &) {
			caught = true;
		} catch (...) {
		}
		assert(caught, sl);
	}

	template <typename Exception, std::invocable<> Callable>
	void assert_no_catch(Callable &&expr,
						 std::source_location sl = std::source_location::current()) {
		bool caught = false;
		try {
			std::forward<Callable>(expr)();
		} catch (const Exception &) {
			caught = true;
		} catch (...) {
		}
		assert(!caught, sl);
	}

	template <typename T>
	void assert_is_equal(T e1, T e2, std::source_location sl = std::source_location::current()) {
		assert(e1 == e2, sl);
	}

	void display(TestContext tc);
	void run(std::ostream &out = std::cerr);

   private:
	unsigned _test_index;			  //! Currently running test procedure
	std::vector<TestContext> _tests;  //! Array of test procedures to run
};

std::ostream &operator<<(std::ostream &out, const Unittest::TestContext &tc);
}  // namespace mephisto

#endif
