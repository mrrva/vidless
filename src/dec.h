
#ifndef VIDLESS_DEC_H
#define VIDLESS_DEC_H
#include "err.h"

namespace vidless {

class dec {
public:
struct arg {
	size_t width = 0, height = 0;
	uint8_t mode = 0;
	byte *surf = nullptr;
};

	dec(const dec::arg &);

	~dec(void);

	void
	operator=(const enc &) = delete;

	int
	status(void) const;

	void
	frame(const byte *, const uint64_t &);

#ifdef DEBUG
	void
	info(void) const;
#endif

private:
struct {
	size_t x, y, step, pixs;
	fmt in;
}	scr;
	byte *surf = nullptr;
	byte  *map = nullptr;
	int status_ = 0;
};
	
}

#endif