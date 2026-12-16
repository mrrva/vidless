
#include <algorithm>
#include <iostream>
#include <cstring>
#include "vidless.h"
#include "def.h"
#include "axis.h"
#include "rgb.h"

#define FMT(src, mode) (src)[mode == vidless::fmt::RGB ? 0 : 2], \
					   (src)[1],								 \
					   (src)[mode == vidless::fmt::RGB ? 2 : 0]

namespace vidless {

enc::enc(const enc::arg &arg) {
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

	RET_IF(status_ != 0);
	scr.fmt = static_cast<fmt>(num);
	scr.x   = arg.width;
	scr.y   = arg.height;
	diff    = arg.diff;
	scr.pixs = scr.x * scr.y;

	const size_t size = scr.step * scr.pixs;
	buff.prev = new byte[size];
	DIE(!buff.prev);

	buff.next = new byte[size];
	DIE(!buff.next);

	buff.frame = new byte[size];
	DIE(!buff.frame);

	buff.map = new byte[scr.pixs];
	DIE(!buff.map);
	std::memset(buff.map, 0, scr.pixs);
#ifdef DEBUG
	LOG("Enc init done.");
#endif
}

enc::~enc(void) {
	if (buff.prev) {
		delete[] buff.prev;
	}
	if (buff.next) {
		delete[] buff.next;
	}
	if (buff.map) {
		delete[] buff.map;
	}
	if (buff.frame) {
		delete[] buff.frame;
	}
}

int
enc::status(void) const {
	return status_;
}

byte *
enc::frame(const byte *ptr, size_t &len) {
	len = 0;
	RET_IF(status_ != 0, nullptr);

	size_t px = 0, width, size, y, height, skip = 0;
	byte *prev = buff.prev;
	byte *next = buff.next;
	byte  *map = buff.map;
	byte  *res = buff.frame;

	/**
	 * Determining max height of the first column of a rectangle.
	 */
	auto find_y = [&](const byte *b, const size_t &y, rgb &buff) {
		DIE(buff.height() > 1);
		for (size_t i = 0; !buff.full() && i < y; i++) {
			b += scr.x * scr.step;
			BREAK_IF(!buff.eq(rgb(FMT(b, scr.fmt)), diff) || !buff.y_pp());
		}
	};

	/**
	 * Verification of column n+1 for height.
	 */
	auto next_y = [&](const byte *b, const size_t &y, rgb &buff) {
		DIE(buff.height() <= 1);
		rgb tmp(FMT(b, scr.fmt), rgb::type::RECT);

		for (size_t i = 0; !tmp.full() && i < y; i++) {
			b += scr.x * scr.step;
			BREAK_IF(tmp.height() == buff.height());
			BREAK_IF(!tmp.eq(rgb(FMT(b, scr.fmt)), diff) || !tmp.y_pp());
		}
		
		RET_IF(tmp.height() >= buff.height(), buff.height());
		RET_IF(tmp.height() == 1, size_t{0});
		RET_IF((buff.width() + 1) * tmp.height() < buff.total(), size_t{0});
		return tmp.height();
	};

	/**
	 * Scanning a specified area, with the option to create a rect or a
	 * line. The object that encompasses the greatest number of pixels
	 * is selected.
	 */
	auto scan = [&](const byte *src, rgb &line, rgb &rect) {
		size_t y = scr.y - px / scr.x - 1, newy;
		bool rok = false, lok = true;
		if (y) {
			find_y(src, y, rect);
			rok = rect.height() > 1;
		}

		src += scr.step;
		for (size_t i = px + 1; i < scr.pixs && (lok || rok); i++, src += scr.step) {
			BREAK_IF(!line.eq(rgb(FMT(src, scr.fmt)), diff));
			if (lok) {
				lok = line.x_pp();
			}
			if (rok) {
				y = (scr.pixs - 1 - i) / scr.x;
				newy = next_y(src, y, rect);
				rok = newy && rect.width() < scr.x;
				NEXT_IF(!rok);
				rok = rect.x_pp();
				NEXT_IF(!rok);
				rect.new_height(newy);
			}
		}

		return rect.total() > line.total();
	};

	/**
	 * The main loop that iterates over all pixels, populating a map
	 * of already-checked areas.
	 */
	for (; px < scr.pixs; px   += width,
						  map  += width,
						  prev += width * scr.step,
						  next += width * scr.step,
						  ptr  += width * scr.step) {
		std::memcpy(next, ptr, scr.step);
		if (*map) {
			width = 1;
			*map  = 0;
			continue;
		}
		if (!fframe && rgb(ptr) == rgb(prev)) {
			width = 1;
			skip++;
			continue;
		}
		if (skip >= scr.x) {
			y = skip / scr.x;
			axis xy(y, axis::type::Y);
			skip -= y * scr.x;
			size  = xy.enc(res);
			res  += size;
			len  += size;
		}
		if (skip) {
			axis xy(skip, axis::type::X);
			skip = 0;
			size = xy.enc(res);
			res += size;
			len += size;
		}

		rgb line(FMT(ptr, scr.fmt), rgb::type::LINE);
		rgb rect(FMT(ptr, scr.fmt), rgb::type::RECT);
		if (scan(ptr, line, rect)) {
			size   = rect.enc(res);
			height = rect.height();
			width  = rect.width();
		}
		else {
			size   = line.enc(res);
			height = line.height();
			width  = line.width();
		}
		for (y = 1; y < height; y++) {
			std::memset(&map[y * scr.x], 1, width);
		}

		std::memset(map, 0, width);
		std::memcpy(next, ptr, scr.step * width);
		res += size;
		len += size;
	}

	fframe = false;
	std::swap(buff.prev, buff.next);
	return buff.frame;
}

#ifdef DEBUG
void
enc::info(void) const {
	std::cout << "Encoder arguments:\n"
			  << "\tInit status: " << status_ << "\n" 
			  << "\tWidth: " << scr.x << "\n"
			  << "\tHeight: " << scr.y << "\n"
			  << "\tRGB diff: " << (int)diff << "\n"
			  << "\tPixel step: " << scr.step << "\n"
			  << "\tOutput mode: ";
	switch (scr.fmt) {
	case fmt::RGB: std::cout << "RGB\n";
				   break;
	case fmt::BGR: std::cout << "BGR\n";
				   break;
	default:	   std::cout << "Incorrect\n";
	}
}
#endif

}
