#include "mephisto/debug/tmpfile.hpp"

using namespace mephisto;

std::unique_ptr<TmpFile> TmpFile::create() {
	auto tmp_file = std::filesystem::temp_directory_path() / "tmp.XXXXXX";

	std::string filename = tmp_file.string();

	std::vector<char> buffer(filename.begin(), filename.end());
	buffer.push_back('\0');

	int file = mkstemp(buffer.data());
	if (file == -1) {
		throw std::runtime_error("Error opening tmp file");
	}

	int status = unlink(buffer.data());
	if (status == -1) {
		throw std::runtime_error("Error unlinking the created tmp file");
	}

	return std::make_unique<TmpFile>(file);
}
