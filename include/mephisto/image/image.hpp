#ifndef _MEPHISTO_IMAGE_H_INCLUDED
#define _MEPHISTO_IMAGE_H_INCLUDED

#include <cstddef>
#include <iostream>
#include <memory>

namespace mephisto {
class Image {
   public:
	enum Format : uint16_t {
		BMP = 0x4D42
	};
	Image();
	Image(const Image&) = default;
	Image(const char* filename);
	~Image();

	// Getters
	const std::byte* data() const;
	unsigned short int depth() const;
	unsigned int width() const;
	unsigned int height() const;

	//! Size of the image in bytes
	std::size_t size() const { return width() * height() * (depth() >> 3); }
	bool is_valid() const;

   private:
	uint32_t _width; //! Image width in pixels
	uint32_t _height; //! Image height in pixels
	uint16_t _depth;//! Image single pixel depth in bits


	//! Loads a image with format BMP from a file
	/**
	 * @param[in] filename Name of the BMP image file
	 */
	void load_bmp(const std::byte* ptr);

	//! Loads a image from a file
	/**
	 * @param[in] filename Name of the image file
	 *
	 * @warning Throw an exception if format is unknown, or if an error occurs during file loading
	 */
	void load_from_file(const char* filename);
	
	std::unique_ptr<std::byte[]> _data; //! Uncompressed raw data of the image 
};
}  // namespace mephisto

#endif
