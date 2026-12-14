#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstddef>
#include <cstdint>

#include "mephisto/image/image.hpp"

using namespace mephisto;

unsigned int reverse_endianness(unsigned int* p) {
	unsigned int result;
	unsigned char* s = (unsigned char*)(p);
	unsigned char* d = (unsigned char*)(&result);
	d[0] = s[3];
	d[1] = s[2];
	d[2] = s[1];
	d[3] = s[0];
	return result;
}

unsigned char compute_mask_index(unsigned int* mask) {
	unsigned char* m = (unsigned char*)(mask);
	for (unsigned char i = 0; i < 4; i++) {
		if (m[i]) {
			return i;
		}
	}
	return 0;
}

void Image::load_bmp_from_file(const char* filename) {
	int fd;	 // file descriptor
	int fs;	 // file status
	(void)fs;
	struct stat st;	 // statut
	unsigned int data_size;
	size_t filesize;

	uint16_t* ptr;	// read data by sizeof(ptr) bytes chunks
	if (-1 == (fd = open(filename, O_RDONLY))) {
	}

	fs = fstat(fd, &st);
	filesize = st.st_size;

	ptr = (uint16_t*)mmap(NULL, filesize, PROT_READ, MAP_SHARED, fd, 0);

	_format.bmp.bmphd.type = ptr[0];
	_format.bmp.bmphd.filesize = *((unsigned int*)(ptr + 1));
	_format.bmp.bmphd.dsa = *((unsigned int*)(ptr + 5));
	_format.bmp.dibhd.dib_size = *((unsigned int*)(ptr + 7));
	_format.bmp.dibhd.width = *((unsigned int*)(ptr + 9));
	_format.bmp.dibhd.height = *((unsigned int*)(ptr + 11));
	_format.bmp.dibhd.depth = ptr[14];
	_format.bmp.dibhd.cmode = (BMPCompressionMode)ptr[15];
	_format.bmp.dibhd.hres = *((unsigned int*)(ptr + 19));
	_format.bmp.dibhd.vres = *((unsigned int*)(ptr + 21));

	data_size = (_format.bmp.dibhd.width * _format.bmp.dibhd.height * _format.bmp.dibhd.depth) / 8;
	_data = std::make_unique<std::byte[]>(data_size);  // /8 because depth is in bits

	std::byte* data_ptr = (std::byte*)(ptr) + _format.bmp.bmphd.dsa;
	uint8_t incr = (uint8_t)(_format.bmp.dibhd.depth / 8);

	switch (_format.bmp.dibhd.cmode) {
		case 0:
			_format.bmp.dibhd.mask_index[0] = 2;
			_format.bmp.dibhd.mask_index[1] = 1;
			_format.bmp.dibhd.mask_index[2] = 0;
			_format.bmp.dibhd.mask_index[3] = 0;
			for (unsigned int count = 0; count < data_size; count += incr) {
				std::byte* s = _data.get() + count;
				std::byte* d = data_ptr + count;
				s[0] = d[2];
				s[1] = d[1];
				s[2] = d[0];
			}
			break;
		case 3:
			_format.bmp.dibhd.mask_index[0] = compute_mask_index((unsigned int*)(ptr + 27));
			_format.bmp.dibhd.mask_index[1] = compute_mask_index((unsigned int*)(ptr + 29));
			_format.bmp.dibhd.mask_index[2] = compute_mask_index((unsigned int*)(ptr + 31));
			_format.bmp.dibhd.mask_index[3] = compute_mask_index((unsigned int*)(ptr + 33));
			for (unsigned int count = 0; count < data_size; count += incr) {
				std::byte* s = _data.get() + count;
				std::byte* d = data_ptr + count;  // >> 1 car typeof(ptr) == unsigned short int
				for (auto channel = 0; channel < incr; channel++) {
					s[channel] = d[_format.bmp.dibhd.mask_index[channel]];
				}
			}
			break;
		default:
			break;
	}

	fs = munmap(ptr, filesize);
	close(fd);
	_valid = true;
}
