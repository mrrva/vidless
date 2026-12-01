
#include "vidless.h"
#include "def.h"
#include "axis.h"
#include "rgb.h"

namespace vidless {

void
axis::operator=(const axis &arg) {
	x = arg.x;
	y = arg.y;
}

bool
axis::operator==(const axis &arg) const {
	return arg.x == x && arg.y == y;
}

bool
axis::operator!=(const axis &arg) const {
	return !operator==(arg);
}

bool
axis::x_pp(void) {
	return false;
}

bool
axis::y_pp(void) {
	return false;
}

bool
axis::full(void) const {
	return true;
}

size_t
axis::width(void) const {
	return x;
}

size_t
axis::height(void) const {
	return y;
}

size_t
axis::enc(byte *) const {
	return 0;
}

size_t
axis::dec(const byte *) {
	return 0;
}

bool
axis::is_it(const byte *ptr) {
	return !rgb::is_it(ptr);
}

bool
axis::x_full(void) const {
	return true;
}

bool
axis::y_full(void) const {
	return true;
}

#ifdef DEBUG

void
axis::info(void) const {
	
}

#endif

}
