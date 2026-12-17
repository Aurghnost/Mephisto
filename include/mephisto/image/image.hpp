#ifndef _MEPHISTO_IMAGE_H_INCLUDED
#define _MEPHISTO_IMAGE_H_INCLUDED

#include <cstddef>
#include <iostream>
#include <memory>

namespace mephisto {
class Image {
   public:
	typedef enum { BMP, PNG, JPEG } FormatType;
	typedef enum {
		BI_RGB = 0,
		BI_RLE8,
		BI_RLE4,
		BI_BITFIELDS,
		BI_JPEG,
		BI_PNG,
		BI_ALPHABITFIELDS,
		BI_CMYK = 11,
		BI_CMYKRLE8,
		BI_CMYKRLE4
	} BMPCompressionMode;

	Image();
	Image(const char* filename);
	~Image();

	void load_from_file(const char* filename);

	std::byte* data();
	unsigned short int depth() const;
	unsigned int width() const;
	unsigned int height() const;

	//! Size of the image in bytes
	std::size_t size() const { return width() * height() * (depth() >> 3); }
	bool is_valid() const;

   private:
	union Format {
		struct BMPFormat {
			struct BMPHeader {
				unsigned short int type;
				unsigned int filesize;	// in bytes
				unsigned int dsa;		// data starting adress // in bytes
			} bmphd;
			struct DIBHeader {
				unsigned int dib_size;
				unsigned int width;		   // in pixels
				unsigned int height;	   // in pixels
				unsigned short int depth;  // in bits
				BMPCompressionMode cmode;
				signed int hres;			 // horizontal res (pixel/meter)
				signed int vres;			 // vertical res (pixel/meter)
				unsigned int mask_index[4];	 // 0 = red, 1 = green, 2 = blue, 3 = alpha
			} dibhd;

		} bmp;
		struct PNGFormat {
		} png;
	} _format;
	FormatType _type;
	std::unique_ptr<std::byte[]> _data;
	bool _valid;

	void load_bmp_from_file(const char* filename);
	void load_png_from_file(const char* filename);
	void load_jpg_from_file(const char* filename);
};
}  // namespace mephisto

#endif
