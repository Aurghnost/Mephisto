#include "mephisto/image/image.hpp"

using namespace mephisto;

Image::Image() { _valid = false; }

Image::Image(const char* filename) {
	_valid = false;
	load_from_file(filename);  // set valid to true

	std::cerr << "Width: " << width() << std::endl;
	std::cerr << "Height: " << width() << std::endl;
	std::cerr << "Depth: " << depth() << std::endl;
	std::cerr << "Size: " << size() << std::endl;
}

Image::~Image() {}

bool Image::is_valid() const { return _valid; }

unsigned short int Image::depth() const {
	switch (_type) {
		case Image::BMP:
			return _format.bmp.dibhd.depth;
		default:
			return 0;
	}
}

std::byte* Image::data() { return _data.get(); }

unsigned int Image::width() const {
	switch (_type) {
		case Image::BMP:
			return _format.bmp.dibhd.width;
		default:
			return 0;
	}
}

unsigned int Image::height() const {
	switch (_type) {
		case Image::BMP:
			return _format.bmp.dibhd.height;
		default:
			return 0;
	}
}

void Image::load_from_file(const char* filename) {
	load_bmp_from_file(filename);
	_type = Image::BMP;
	// switch (_type) {
	// case Image::BMP:

	// 	break;
	// case Image::PNG:
	// 	break;
	// case Image::JPEG:
	// 	break;
	// }
}
