#ifndef _MEPHISTO_IMAGE_BMP_H_INCLUDED
#define _MEPHISTO_IMAGE_BMP_H_INCLUDED

#include <cstdint>

#pragma pack(1)

enum BMPCompressionMode : uint32_t {
	BI_RGB = 0, //! No compression
	BI_RLE8, //! Run-length encoding 8-bits per pixel (8-bpp)
	BI_RLE4, //! Run-length encoding 4-bits per pixel (4-bpp)
	BI_BITFIELDS, //! restricted to 16-bpp or 32-bpp
	BI_JPEG, //! Raw data embeds a JPEG image
	BI_PNG, //! Raw data embeds a PNG image
	BI_ALPHABITFIELDS,
	BI_CMYK = 11,
	BI_CMYKRLE8,
	BI_CMYKRLE4
};

/**
 * Specify the Windows BMP Format version.
 * The enum values are exactly the header's size in bytes.
 */
enum HeaderVersion : uint32_t {
	BITMAPCOREHEADER = 12,
	BITMAPINFOHEADER = 40, //! Windows 3.0, adds compression modes and extends image width/height storage to 4 bytes
	BITMAPV4HEADER = 108, //! Windows NT 4.0, Windows 95, adds color space type and gamme correction
	BITMAPV5HEADER = 124 //! Windows 2000, Windows 98, adds rendering intent and ICC color profiles
};

/**
 * First bytes of any BMP file.
 */
struct __attribute__((packed)) BMPFileHeader {
	uint16_t type; //! Must be 0x424D ('BM' in ASCII)
	uint32_t filesize;	//! Size in bytes of the image file
	uint32_t reserved; //! Must be zero
	uint32_t dsa;		//! Pixels array starting address as an offset in bytes of the file start
	HeaderVersion version; //! Version of the header, is it's size
};

struct __attribute__((packed)) BMPCoreHeader {
	uint16_t width;		   //! Image width in pixels
	uint16_t height;	   //! Image height in pixels
	uint16_t planes;	   //! Number of color planes, must be 1
	uint16_t depth;  //! Number of bits per pixel
};

struct __attribute__((packed)) BMPInfoHeader {
	uint32_t width;		   //! Image width in pixels
	uint32_t height;	   //! Image height in pixels
	uint16_t planes;	   //! Number of color planes, must be 1
	uint16_t depth;  //! Number of bits per pixel
	BMPCompressionMode compression; //! Compression method used
	uint32_t size; //! Raw size of the image, i.e. without compression (should be width * height * depth in bits)
	int32_t hres;			 //! Horizontal resolution in pixels per meter
	int32_t vres;			 //! Vertical resolution in pixels per meter
	uint32_t color_used; //! Number of color table entries used by the BMP
	uint32_t color_important_count; //! Count of the considered important colors to display, 0 if all are
};

enum BMPColorSpace : uint32_t {
	LCS_CALIBRATED_RGB = 0,
	LCS_sRGB = 0x73524742,
	LCS_WINDOWS_COLOR_SPACE = 0x57696E20,
	PROFILE_LINKED = 0x4C494E4B,
	PROFILE_EMBEDDED = 0x4D424544
};

enum BMPRenderingIntent : uint32_t {
	LCS_GM_BUSINESS = 1 << 0,
	LCS_GM_GRAPHICS = 1 << 1,
	LCS_GM_IMAGES = 1 << 2,
	LCS_GM_ABS_COLORIMETRIC = 1 << 3,
};

struct __attribute__((packed)) BMPV4Header {
	BMPInfoHeader info_header;
	uint32_t mask_index[4];	 //! Indicates an eventual pixels permutation (0 = red, 1 = green, 2 = blue, 3 = alpha)
	BMPColorSpace color_space;
	uint32_t color_space_endpoints[9];//! Only used if color_space is LCS_CALIBRATED_RGB
	uint16_t gamma_red[2]; //! Gamma response curve for the red channel, as a 16.16 unsigned fixed point
	uint16_t gamma_green[2]; //! Gamma response curve for the green channel, as a 16.16 unsigned fixed point
	uint16_t gamma_blue[2]; //! Gamma response curve for the blue channel, as a 16.16 unsigned fixed point
};

struct __attribute__((packed)) BMPV5Header {
	BMPV4Header v4_header;
	BMPRenderingIntent rendering_intent;
	uint32_t profile_data;
	uint32_t profile_size;
	uint32_t reserved; //! Should be zero
};

#endif
