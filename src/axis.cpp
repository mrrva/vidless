
#include <cstring>
#include <netinet/in.h>
#include "vidless.h"
#include "def.h"
#include "axis.h"
#include "rgb.h"

namespace vidless {
namespace {

namespace encode {

inline size_t
a08(byte *ptr, const size_t &num, axis::type type) {
	uint8_t &buff = *reinterpret_cast<uint8_t *>(ptr);
	buff = (type == axis::type::Y ? 0x20 : 0x00) | ((num - 1) & 0x1F);
	return 1;
}

inline size_t
a16(byte *ptr, const size_t &num, axis::type type) {
	uint16_t &buff = *reinterpret_cast<uint16_t *>(ptr);
	buff = (type == axis::type::Y ? 0x5000 : 0x4000) | ((num - 1) & 0xFFF);
	buff = htons(buff);
	return 2;
}

inline size_t
a24(byte *ptr, const size_t &num, axis::type type) {
	uint32_t &buff = *reinterpret_cast<uint32_t *>(ptr);
	buff = (type == axis::type::Y ? 0x70000000 : 0x60000000) | (((num - 1) & 0xFFFFF) << 8);
	buff = htonl(buff);
	return 3;
}

}

namespace decode {

inline size_t
a08(const byte *ptr, size_t &num, axis::type &type) {
	const uint8_t &buff = *reinterpret_cast<const uint8_t *>(ptr);
	num  = buff & 0x1F;
	type = buff & 0x20 ? axis::type::Y : axis::type::X;
	num++;
	return 1;
}

inline size_t
a16(const byte *ptr, size_t &num, axis::type &type) {
	const uint16_t buff = ntohs(*reinterpret_cast<const uint16_t *>(ptr));
	num  = buff & 0x0FFF;
	type = buff & 0x1000 ? axis::type::Y : axis::type::X;
	num++;
	return 2;
}

inline size_t
a24(const byte *ptr, size_t &num, axis::type &type) {
	uint32_t buff = 0;
	std::memcpy(&buff, ptr, 3);
	buff = ntohl(buff);
	num  = (buff & 0xFFFFF00) >> 8;
	type =  buff & 0x10000000 ? axis::type::Y : axis::type::X;
	num++;
	return 3;
}

}
}

axis::axis(const size_t &val, axis::type tp) {
	DIE(!val);
	num = val;
	mode = tp;
}

void
axis::operator=(const axis &arg) {
	num  = arg.num;
	mode = arg.mode;
}

bool
axis::operator==(const axis &arg) const {
	return arg.num == num && arg.mode == mode;
}

bool
axis::operator!=(const axis &arg) const {
	return !operator==(arg);
}

bool
axis::full(void) const {
	return num >= 1048576;
}

bool
axis::is_y(void) const {
	return mode == axis::type::Y;
}

bool
axis::is_x(void) const {
	return mode == axis::type::X;
}

size_t
axis::value(void) const {
	return num;
}

size_t
axis::enc(byte *buff) const {
	RET_IF(num <   33 , encode::a08(buff, num, mode));
	return num < 4097 ? encode::a16(buff, num, mode)
					  : encode::a24(buff, num, mode);
}

size_t
axis::dec(const byte *from) {
	byte head = *from & 0x60;
	RET_IF(head == 0x60, decode::a24(from, num, mode));
	RET_IF(head == 0x40, decode::a16(from, num, mode));
	return decode::a08(from, num, mode);
}

bool
axis::is_it(const byte *ptr) {
	return !rgb::is_it(ptr);
}

#ifdef DEBUG

void
axis::info(void) const {
	std::cout << "Axis data:\n"
			  << "\tValue: " << num << "\n"
			  << "\tMode: " << (is_y() ? "Y" : "X") << "\n";
}

#endif

}