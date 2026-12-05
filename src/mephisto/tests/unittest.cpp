#include "mephisto/tests/unittest.hpp"

using namespace mephisto;

Unittest::Unittest() :  _test_index(0), _tests{} {

}

Unittest::~Unittest() {

}

Unittest::AssertContext::AssertContext(bool success) : success(success) {}
Unittest::AssertContext::AssertContext(bool success, std::source_location sl) : 
	success(success),
	sl(sl)
{}

Unittest::TestContext::TestContext(const char * name, test_proc_t t) : testname(name), test(t) {}

void Unittest::add_test(const char * testname, test_proc_t t) {
	_tests.push_back(TestContext(testname, t));
}

void Unittest::assert_succ(bool expr, std::source_location sl) {
	TestContext &tc = _tests[_test_index];
	tc.asserts_context.push_back(AssertContext(expr, sl));
}

void Unittest::assert_fail(bool expr, std::source_location sl) {
	assert_succ(!expr, sl);
}

void Unittest::run() {
	for (_test_index = 0; _test_index < _tests.size(); _test_index++) {
		TestContext &tc = _tests[_test_index];
		std::cerr << "\033[94m" << tc.testname << "\033[0m" << std::endl;
		tc.test(*this);
		std::cerr << tc;
	}
}

std::ostream &mephisto::operator<<(std::ostream &out, const Unittest::TestContext &tc) {
	bool got_error = false;
	for (Unittest::AssertContext ac : tc.asserts_context) {
		got_error = got_error || (!ac.success);
		if (!ac.success) {
			out << "\t| \033[91m" << "ASSERTION FAILED: " << std::endl
				<< "\tfile: " << ac.sl.file_name() 
				<< " (l." << ac.sl.line() << ":" << ac.sl.column() << ")" << std::endl
				<< "\tin test function \"" << ac.sl.function_name() << "\"" 
				<< "\033[0m" << std::endl;
		}
	}
	out << (got_error ? "\033[91mTEST FAILED" : "\033[92mTEST PASSED") << "!\033[0m" << std::endl;
	return out;
}
