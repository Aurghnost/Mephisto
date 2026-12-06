#include "mephisto/tests/benchmark.hpp"

using namespace mephisto;

void _noopy_origin() {
}

void Benchmark::run() {
	warmup_RDTSC();
	steady_start = std::chrono::steady_clock::now();
	c_start = clock();
	func_ptr();
	c_end = clock();
	steady_end = std::chrono::steady_clock::now();
}

std::ostream& mephisto::operator<<(std::ostream & out, const Benchmark& b) {
	out 
		<< "CPU cycles : " << (b.c_end - b.c_start - b._correctionFactor) 
		<< ", CPU time : " << (double)(b.c_end - b.c_start - b._correctionFactor) / (double)CLOCKS_PER_SEC << " seconds" << std::endl
		<< "Correction factor " << b._correctionFactor << " clocks" << std::endl
		<< "Measurement Accuracy (in clocks) : " << b._accuracy << std::endl
		<< "Real time : " << std::chrono::duration<double>(b.steady_end - b.steady_start).count() << " s" << std::endl;
	return out;
}
