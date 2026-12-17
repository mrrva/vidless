
#include <iostream>
#include <cstring>
#include "vidless.h"
#include "def.h"
#include "rgb.h"
#include "axis.h"

namespace vidless {

dec::dec(const dec::arg &arg) {
	if (!arg.width) {
		status_ = -1;
	}
	if (!arg.height) {
		status_ = -2;
	}

	uint8_t num = arg.mode & 0x0C;
	if (!num) {
		status_ = -3;
	}

	scr.step = num == step::BIT32 ? 4 : 3;
	num = arg.mode & 0x03;
	if (!num) {
		status_ = -4;
	}
	if (!arg.surf) {
		status_ = -5;
	}

	RET_IF(status_ != 0);
	scr.in = static_cast<fmt>(num);
	scr.x  = arg.width;
	scr.y  = arg.height;
	surf   = arg.surf;

	scr.pixs = scr.x * scr.y;
	map = new byte[scr.pixs];
	DIE(!map);
	std::memset(map, 0, scr.pixs);
#ifdef DEBUG
	LOG("Dec init done.");
#endif
}

dec::~dec(void) {
	RET_IF(!map);
	delete[] map;
}

int
dec::status(void) const {
	return status_;
}

void
dec::frame(const byte *msg, const uint64_t &size) {
	size_t shift, num, x, y, skip, total = 0;
	byte *buff = surf, *mptr = map;
	rgb block;
	axis xy;

	for (uint64_t i = 0; i < size; i += shift, msg += shift) {
		if (axis::is_it(msg)) {
			shift = xy.dec(msg);
			num   = xy.is_x() ? xy.value() : 0;
			num  += xy.is_y() ? xy.value() * scr.x : 0;
			for (skip = 0; skip < num; buff += scr.step,
									   skip += *mptr ? 0 : 1,
									   total++, *mptr++ = 0);
			continue;
		}

		for (; *mptr; *mptr++ = 0, buff += scr.step, total++);
		shift = block.dec(msg);
		for (x = 0; x < block.width(); x++, buff += scr.step,
									   total++, *mptr++ = 0) {
			for (y = 0; y < block.height(); y++) {
				num = y * scr.x;
				if (y && block.is_rect()) {
					mptr[num] = 1;
				}

				num *= scr.step;
				buff[  num] = scr.in == fmt::RGB ? block.red()
												 : block.blue();
				buff[++num] = block.green();
				buff[++num] = scr.in == fmt::RGB ? block.blue()
												 : block.red();
			}
		}
	}

	std::memset(mptr, 0, scr.pixs - total);
}

#ifdef DEBUG
void
dec::info(void) const {
	std::cout << "Decoder arguments:\n"
			  << "\tInit status: " << status_ << "\n" 
			  << "\tWidth: " << scr.x << "\n"
			  << "\tHeight: " << scr.y << "\n"
			  << "\tPixel step: " << scr.step << "\n"
			  << "\tInput mode: ";
	switch (scr.in) {
	case fmt::RGB: std::cout << "RGB\n";
				   break;
	case fmt::BGR: std::cout << "BGR\n";
				   break;
	default:	   std::cout << "Incorrect\n";
	}
}
#endif

}