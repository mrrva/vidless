
#ifndef VIDLESS_AXIS_H
#define VIDLESS_AXIS_H
#include "err.h"

namespace vidless {

class axis {
public:
	axis(void) { }

	void
	operator=(const axis &);

	bool
	operator==(const axis &) const;

	bool
	operator!=(const axis &) const;

	bool
	x_pp(void);

	bool
	y_pp(void);

	bool
	full(void) const;

	size_t
	width(void) const;

	size_t
	height(void) const;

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

private:
	bool
	x_full(void) const;

	bool
	y_full(void) const;

protected:
	size_t x = 0, y = 0;
};

}

#endif