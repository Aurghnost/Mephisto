#include <cstring>
#include <cstddef>
#include <cstdint>

#include "mephisto/image/image.hpp"
#include "mephisto/image/formats/bmp.hpp"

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

// TODO:
// for now, the supported masks are bytes permutations,
// but masks could be any bitmask.
// The Compute Mask function should be applied to each image pixels
// because the bitmask is already an uncompressible information format.
// However, most of BMP images use byte level permutation, so no issue should appear most of the time
unsigned int compute_mask_index(unsigned int mask) {
	unsigned char* m = (unsigned char*)(&mask);
	for (unsigned char i = 0; i < 4; i++) {
		if (m[i]) {
			return i;
		}
	}
	return 0;
}

void Image::load_bmp(const std::byte* ptr) {
	BMPFileHeader fh = *((BMPFileHeader*)ptr);

	ptr += sizeof(BMPFileHeader);

	BMPCompressionMode compression = BI_RGB;
	uint32_t mask_index[4] = {2, 1, 0, 0};

	switch (fh.version) {
		case BITMAPCOREHEADER: {
			BMPCoreHeader hd = *((BMPCoreHeader*)ptr);
			_width = hd.width;
			_height = hd.height;
			_depth = hd.depth;
							   }
			break;
		case BITMAPV5HEADER:
		case BITMAPV4HEADER:
		case BITMAPINFOHEADER: {
			BMPV5Header hd;
			memcpy(&hd, ptr, fh.version - 4); // substracting 4 because officially the "version" field of 4 bytes
											  // is part of the BMP header and not of the file header
			_width = hd.v4_header.info_header.width;
			_height = hd.v4_header.info_header.height;
			_depth = hd.v4_header.info_header.depth;

			compression = hd.v4_header.info_header.compression;

			// reverse order is due to endianness issues
			mask_index[0] = compute_mask_index(hd.v4_header.mask_index[2]);
			mask_index[1] = compute_mask_index(hd.v4_header.mask_index[3]);
			mask_index[2] = compute_mask_index(hd.v4_header.mask_index[0]);
			mask_index[3] = compute_mask_index(hd.v4_header.mask_index[1]);
							   }
			break;
		default: 
			throw std::runtime_error("Unknown BMP File Format version");
	}

	uint16_t incr = _depth >> 3;
	uint32_t data_size = (_width * _height) * incr;

	_data = std::make_unique<std::byte[]>(data_size);

	std::byte* data_ptr = (std::byte*)(ptr) + fh.dsa;

	switch (compression) {
		case BI_RGB:
			for (unsigned int count = 0; count < data_size; count += incr) {
				std::byte* d = _data.get() + count;
				std::byte* s = data_ptr + count;
				d[0] = s[2];
				d[1] = s[1];
				d[2] = s[0];
			}
			break;
		case BI_BITFIELDS:
			for (unsigned int count = 0; count < data_size; count += incr) {
				std::byte* d = _data.get() + count;
				std::byte* s = data_ptr + count; 
				for (auto channel = 0; channel < incr; channel++) {
					d[channel] = s[mask_index[channel]];
				}
			}
			break;
		default:
			throw std::runtime_error("BMP Compression mode is not currently supported");
	}
}
