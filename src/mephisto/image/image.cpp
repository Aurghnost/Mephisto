#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "mephisto/image/image.hpp"


using namespace mephisto;

Image::Image() {}

Image::Image(const char* filename) {
	load_from_file(filename);
}

Image::~Image() {}

unsigned short int Image::depth() const {
	return _depth;
}

const std::byte* Image::data() const { return _data.get(); }

unsigned int Image::width() const {
	return _width;
}

unsigned int Image::height() const {
	return _height;
}

void Image::load_from_file(const char* filename) {	
	int fd;	 // file descriptor
	int fs;	 // file status
	(void)fs;
	struct stat st;	 // status
	size_t filesize;

	std::byte* ptr;
	if (-1 == (fd = open(filename, O_RDONLY))) {
		throw std::runtime_error("Error opening image file");
	}

	fs = fstat(fd, &st);
	filesize = st.st_size;

	ptr = (std::byte*)mmap(NULL, filesize, PROT_READ, MAP_SHARED, fd, 0);
	if (ptr == MAP_FAILED) {
		throw std::runtime_error("Error on image file memory mapping");
	}

	Image::Format format = *((Image::Format*)ptr);
	switch (format) {
		case BMP:
			load_bmp(ptr);
			break;
		default:
			throw std::runtime_error("Image File Format unsupported yet.");
	}

	fs = munmap(ptr, filesize);
	if (fs == -1) {
		throw std::runtime_error("Error unmapping an image file");
	}
	close(fd);
}
