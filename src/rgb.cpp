
#include <cstring>
#include <cmath>
#include <netinet/in.h>
#include "vidless.h"
#include "rgb.h"
#include "def.h"
#include "pal.h"

#define RGB24_TO_UINT32(r, g, b, buff)		\
	buff = 0;								\
	buff = (((uint32_t)(r * 15)) << 16)		\
		 | (((uint32_t)(g * 15)) <<  8)		\
		 | 			   (b * 15);

#define UINT32_TO_RGB24(buff, r, g, b)		\
	(r) = (((buff) & 0xFF0000) >> 16) / 15;	\
	(g) = (((buff) & 0x00FF00) >>  8) / 15;	\
	(b) =  ((buff) & 0x0000FF)		  / 15;

#define RGB12_TO_RGB24(buff, r, g, b)	 	\
	(r) = (((buff) & 0x0F00) >> 8); 		\
	(g) = (((buff) & 0x00F0) >> 4); 		\
	(b) =  ((buff) & 0x000F);

#define RGB24_TO_RGB12(r, g, b, buff)	 	\
	buff = 0;								\
	buff = (((r) & 0x0F) << 8)			 	\
		 | (((g) & 0x0F) << 4)		 		\
		 |  ((b) & 0x0F);

#if !defined(htonll)
#if __BIG_ENDIAN__
#define htonll(num) (num)
#define ntohll(num) (num)
#else
#define htonll(num) (((uint64_t)htonl((num) & 0xFFFFFFFF) << 32) | htonl((num) >> 32))
#define ntohll(num) (((uint64_t)ntohl((num) & 0xFFFFFFFF) << 32) | ntohl((num) >> 32))
#endif
#endif

namespace vidless {
namespace {
namespace line {
namespace encode {

inline size_t
pal08(byte *ptr, const size_t &num, uint8_t cid) {
	uint8_t &buff = *reinterpret_cast<uint8_t *>(ptr);
	buff = 0x80 | (((num - 1) & 0x03) << 4) | (cid & 0x0F);
	return 1;
}

inline size_t
pal16(byte *ptr, const size_t &num, uint8_t cid) {
	uint16_t &buff = *reinterpret_cast<uint16_t *>(ptr);
	buff = 0xC000 | (((num - 1) & 0x3F) << 7) | (cid & 0x7F);
	buff = htons(buff);
	return 2;
}

inline size_t
l24(byte *ptr, const size_t &num, byte r, byte g, byte b) {
	uint32_t &buff = *reinterpret_cast<uint32_t *>(ptr);
	uint32_t rgb12;
	RGB24_TO_RGB12(r, g, b, rgb12);
	buff = 0xE0000000 | (((num - 1) & 0x7F) << 20) | (rgb12 << 8);
	buff = htonl(buff);
	return 3;
}

inline size_t
l32(byte *ptr, const size_t &num, byte r, byte g, byte b) {
	uint32_t &buff = *reinterpret_cast<uint32_t *>(ptr);
	uint16_t rgb12;
	RGB24_TO_RGB12(r, g, b, rgb12);
	buff = 0xF0000000 | (((num - 1) & 0x7FFF) << 12) | rgb12;
	buff = htonl(buff);
	return 4;
}

}

namespace decode {

inline size_t
pal08(const byte *ptr, size_t &num, byte &r, byte &g, byte &b) {
	const uint8_t &buff = *reinterpret_cast<const uint8_t *>(ptr);
	uint8_t cid;
	num = (buff & 0x30) >> 4;
	cid =  buff & 0x0F;
	UINT32_TO_RGB24(pal::colors[cid], r, g, b);
	num++;
	return 1;
}

inline size_t
pal16(const byte *ptr, size_t &num, byte &r, byte &g, byte &b) {
	const uint16_t buff = ntohs(*reinterpret_cast<const uint16_t *>(ptr));
	uint8_t cid, mul = 0;
	num = (buff & 0x1F80) >> 7;
	cid =  buff & 0x007F;
	UINT32_TO_RGB24(pal::colors[cid], r, g, b);
	num++;
	return 2;
}

inline size_t
l24(const byte *ptr, size_t &num, byte &r, byte &g, byte &b) {
	uint32_t buff = 0;
	uint16_t rgb  = 0;
	std::memcpy(&buff, ptr, 3);
	buff = ntohl(buff);
	num = (buff & 0x07F00000) >> 20;
	rgb = (buff & 0x000FFF00) >>  8;
	RGB12_TO_RGB24(rgb, r, g, b);
	num++;
	return 3;
}

inline size_t
l32(const byte *ptr, size_t &num, byte &r, byte &g, byte &b) {
	const uint32_t buff = ntohl(*reinterpret_cast<const uint32_t *>(ptr));
	uint16_t rgb = 0;
	num = (buff & 0x07FFF000) >> 12;
	rgb =  buff & 0x00000FFF;
	RGB12_TO_RGB24(rgb, r, g, b);
	num++;
	return 4;
}

}
}

namespace rect {
namespace encode {

inline size_t
r24(byte *ptr, const size_t &x, const size_t &y, byte r, byte g, byte b) {
	uint32_t &buff = *reinterpret_cast<uint32_t *>(ptr);
	uint32_t rgb12;
	RGB24_TO_RGB12(r, g, b, rgb12);
	buff = 0xE8000000 | (((x - 1) & 0x0F) << 23) | (((y - 1) & 0x07) << 20) | (rgb12 << 8);
	buff = htonl(buff);
	return 3;
}

inline size_t
r32(byte *ptr, const size_t &x, const size_t &y, byte r, byte g, byte b) {
	uint32_t &buff = *reinterpret_cast<uint32_t *>(ptr);
	uint16_t rgb12;
	RGB24_TO_RGB12(r, g, b, rgb12);
	buff = 0xF8000000 | (((x - 1) & 0x7F) << 19) | (((y - 1) & 0x7F) << 12) | rgb12;
	buff = htonl(buff);
	return 4;
}

inline size_t
r40(byte *ptr, const size_t &x, const size_t &y, byte r, byte g, byte b) {
	uint64_t &buff = *reinterpret_cast<uint64_t *>(ptr);
	uint64_t rgb12;
	RGB24_TO_RGB12(r, g, b, rgb12);
	buff = 0xFC00000000000000 | (((x - 1) & 0x7FF) << 47) | (((y - 1) & 0x7FF) << 36) | (rgb12 << 24);
	buff = htonll(buff);
	return 5;
}

}

namespace decode {

inline size_t
r24(const byte *ptr, size_t &x, size_t &y, byte &r, byte &g, byte &b) {
	uint32_t buff = 0;
	uint16_t rgb  = 0;
	std::memcpy(&buff, ptr, 3);
	buff = ntohl(buff);
	x   = (buff & 0x07800000) >> 23;
	y   = (buff & 0x00700000) >> 20;
	rgb = (buff & 0x000FFF00) >>  8;
	RGB12_TO_RGB24(rgb, r, g, b);
	x++;
	y++;
	return 3;
}

inline size_t
r32(const byte *ptr, size_t &x, size_t &y, byte &r, byte &g, byte &b) {
	const uint32_t buff = ntohl(*reinterpret_cast<const uint32_t *>(ptr));
	uint16_t rgb = 0;
	x   = (buff & 0x07F80000) >> 19;
	y   = (buff & 0x0007F000) >> 12;
	rgb =  buff & 0x00000FFF;
	RGB12_TO_RGB24(rgb, r, g, b);
	x++;
	y++;
	return 4;
}

inline size_t
r40(const byte *ptr, size_t &x, size_t &y, byte &r, byte &g, byte &b) {
	uint64_t buff = 0;
	uint16_t rgb  = 0;
	std::memcpy(&buff, ptr, 5);
	buff = ntohll(buff);
	x    = (buff & 0x3FF800000000000) >> 47;
	y    = (buff & 0x0007FF000000000) >> 36;
	rgb  = (buff & 0x000000FFF000000) >> 24;
	RGB12_TO_RGB24(rgb, r, g, b);
	x++;
	y++;
	return 5;
}

}
}
}

rgb::rgb(const rgb &arg) {
	operator=(arg);
}

rgb::rgb(byte a, byte c, byte d, rgb::type e) {
	r = static_cast<byte>((a / 255.) * 220 + 16) / 15;
	g = static_cast<byte>((c / 255.) * 220 + 16) / 15;
	b = static_cast<byte>((d / 255.) * 220 + 16) / 15;
	x = 1;
	y = 1;
	mode = e;
}

rgb::rgb(const byte *ptr, rgb::type e) {
	r = static_cast<byte>((ptr[0] / 255.) * 220 + 16) / 15;
	g = static_cast<byte>((ptr[1] / 255.) * 220 + 16) / 15;
	b = static_cast<byte>((ptr[2] / 255.) * 220 + 16) / 15;
	x = 1;
	y = 1;
	mode = e;
}

void
rgb::operator=(const rgb &arg) {
	mode = arg.mode;
	r = arg.r;
	g = arg.g;
	b = arg.b;
	x = arg.x;
	y = arg.y;
}

bool
rgb::operator==(const rgb &arg) const {
	return r == arg.r && g == arg.g && b == arg.b
		&& x == arg.x && y == arg.y;
}

bool
rgb::operator!=(const rgb &arg) const {
	return !operator==(arg);
}

bool
rgb::x_pp(void) {
	RET_IF(x_full(), false);
	x++;
	return true;
}

bool
rgb::y_pp(void) {
	RET_IF(y_full(), false);
	y++;
	return true;
}

void
rgb::new_height(const size_t &newy) {
	DIE(!newy);
	y = newy;
}

bool
rgb::full(void) const {
	return x_full() || y_full();
}

bool
rgb::is_line(void) const {
	return mode == rgb::type::LINE;
}

bool
rgb::is_rect(void) const {
	return mode == rgb::type::RECT || y > 1;
}

byte
rgb::red(void) const {
	return r * 15;
}

byte
rgb::green(void) const {
	return g * 15;
}

byte
rgb::blue(void) const {
	return b * 15;
}

size_t
rgb::width(void) const {
	return x;
}

size_t
rgb::height(void) const {
	return y;
}

bool
rgb::eq(const rgb &arg, uint8_t diff) const {
	return std::abs(arg.r - r) + std::abs(arg.g - g)
		 + std::abs(arg.b - b) <= diff;
}

size_t
rgb::total(void) const {
	return x * y;
}

size_t
rgb::enc(byte *buff) const {
	if (is_rect()) {
		RET_IF(y <   9 && x <  17 , rect::encode::r24(buff, x, y, r, g, b));
		return y < 129 && x < 129 ? rect::encode::r32(buff, x, y, r, g, b)
								  : rect::encode::r40(buff, x, y, r, g, b);
	}
	if (x < 65) {
		uint32_t rgb24;
		RGB24_TO_UINT32(r, g, b, rgb24);
		uint8_t cid = pal::id(rgb24);
		RET_IF(cid < 16 && x < 5, line::encode::pal08(buff, x, cid));
		RET_IF(cid != pal::total, line::encode::pal16(buff, x, cid));
	}

	return x < 129 ? line::encode::l24(buff, x, r, g, b)
				   : line::encode::l32(buff, x, r, g, b);
}

size_t
rgb::dec(const byte *from) {
	byte head = *from;
	y = 1;

	// 40 bit rect.
	head &= 0xFC;
	RET_IF(head == 0xFC, rect::decode::r40(from, x, y, r, g, b));

	// 32 bit blocks.
	head &= 0xF8;
	RET_IF(head == 0xF8, rect::decode::r32(from, x, y, r, g, b));
	RET_IF(head == 0xF0, line::decode::l32(from, x, r,    g, b));

	// 24 bit blocks.
	head &= 0xE8;
	RET_IF(head == 0xE8, rect::decode::r24(from, x, y, r, g, b));
	RET_IF(head == 0xE0, line::decode::l24(from, x,    r, g, b));

	// 8 bit blocks.
	head &= 0xC0;
	return head == 0xC0 ? line::decode::pal16(from, x, r, g, b)
						: line::decode::pal08(from, x, r, g, b);
}

bool
rgb::is_it(const byte *ptr) {
	return *ptr & 0x80;
}

bool
rgb::x_full(void) const {
	return is_line() ? (x >= 32768) : (x >= 2048);
}

bool
rgb::y_full(void) const {
	return is_rect() ? (y >= 2048) : (y >= 1);
}

#ifdef DEBUG
void
rgb::info(void) const {
	std::cout << "RGB data:\n"
			  << "\tR: " << std::hex << (int)r << "\n"
			  << "\tG: " << std::hex << (int)g << "\n"
			  << "\tB: " << std::hex << (int)b << "\n"
			  << "\tX: " << std::dec << x << "\n"
			  << "\tY: " << std::dec << y << "\n"
			  << "\tMode: " << (is_rect() ? "RECT" : "LINE") << "\n";
}
#endif

}