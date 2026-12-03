
#ifndef VIDLESS_AXIS_H
#define VIDLESS_AXIS_H
#include "err.h"

namespace vidless {

class axis {
public:
enum type {
	X, Y
};

	axis(void) { }

	axis(const size_t &, axis::type);

	void
	operator=(const axis &);

	bool
	operator==(const axis &) const;

	bool
	operator!=(const axis &) const;

	bool
	full(void) const;

	bool
	is_y(void) const;

	bool
	is_x(void) const;

	size_t
	value(void) const;

	size_t
	enc(byte *) const;

	size_t
	dec(const byte *);

	static bool
	is_it(const byte *);

#ifdef DEBUG
	void
	info(void) const;
#endif

protected:
	size_t num = 1;
	axis::type mode = axis::type::X;
};

}

#endif