#ifndef _MEPHISTO_TEST_TMPFILE_H_INCLUDED
#define _MEPHISTO_TEST_TMPFILE_H_INCLUDED

#include <unistd.h>

#include <ext/stdio_filebuf.h>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace mephisto {
/**
 * Filestream handler specialized for temporary files.
 * Usage:
 * auto tmp = TmpFile::create();
 */
class TmpFile : public std::iostream {
   public:
	explicit TmpFile(int fd) : std::iostream(nullptr), _buffer(fd, std::ios::in | std::ios::out) {
		rdbuf(&_buffer);
	}

	static std::unique_ptr<TmpFile> create();

   private:
	__gnu_cxx::stdio_filebuf<char> _buffer;
};

}  // namespace mephisto
#endif	// !_MEPHISTO_TEST_TMPFILE_H_INCLUDED
