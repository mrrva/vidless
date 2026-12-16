
#ifndef VIDLESS_RGB_H
#define VIDLESS_RGB_H
#include "err.h"

namespace vidless {

class rgb {
public:
enum type {
	LINE, RECT
};
	rgb(const rgb &);

	rgb(byte r = 0, byte g = 0, byte b = 0, rgb::type t = rgb::type::LINE);

	rgb(const byte *ptr, rgb::type t = rgb::type::LINE);

	void
	operator=(const rgb &);

	bool
	operator==(const rgb &) const;

	bool
	operator!=(const rgb &) const;

	bool
	x_pp(void);

	bool
	y_pp(void);

	void
	new_height(const size_t &);

	bool
	full(void) const;

	bool
	is_line(void) const;

	bool
	is_rect(void) const;

	byte
	red(void) const;

	byte
	green(void) const;

	byte
	blue(void) const;

	size_t
	width(void) const;

	size_t
	height(void) const;

	bool
	eq(const rgb &, uint8_t) const;

	size_t
	total(void) const;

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
	byte r, g, b;
	size_t x, y;
	rgb::type mode;
};

}

#endif


