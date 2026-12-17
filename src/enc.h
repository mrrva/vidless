
#ifndef VIDLESS_ENC_H
#define VIDLESS_ENC_H
#include "err.h"

namespace vidless {

class enc {
public:
struct arg {
	size_t width = 0, height = 0;
	uint8_t mode = 0;
	uint8_t diff = 0;
};

	enc(const enc::arg &);

	~enc(void);

	void
	operator=(const enc &) = delete;

	int
	status(void) const;

	byte *
	frame(const byte *, uint64_t &);

#ifdef DEBUG
	void
	info(void) const;
#endif

private:
struct {
	size_t x, y, step, pixs;
	vidless::fmt fmt;
}	scr;
struct {
	byte *prev  = nullptr;
	byte *next  = nullptr;
	byte *map   = nullptr;
	byte *frame = nullptr;
}	buff;
	int status_ = 0;
	bool fframe = true;
	uint8_t diff;
};

}

#endif