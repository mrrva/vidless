
#ifndef VIDLESS_H
#define VIDLESS_H
#define VIDLESS_RAW_32BIT 4
#define VIDLESS_RAW_24BIT 8
#define VIDLESS_FMT_RGB   1
#define VIDLESS_FMT_BGR   2

#ifdef __cplusplus

#include <cstddef>
#include <inttypes.h>

namespace vidless {

using byte = unsigned char;

enum step : uint8_t {
	BIT32 = VIDLESS_RAW_32BIT,
	BIT24 = VIDLESS_RAW_24BIT
};

enum fmt : uint8_t {
	RGB = VIDLESS_FMT_RGB,
	BGR = VIDLESS_FMT_BGR
};

}

#include "enc.h"
#include "dec.h"

extern "C" {
#endif

typedef struct vidless_enc_s vidless_enc;
typedef struct vidless_dec_s vidless_dec;

vidless_enc *
vidless_enc_init(size_t, size_t, uint8_t, uint8_t);

void
vidless_enc_free(vidless_enc *);

vidless_dec *
vidless_dec_init(size_t, size_t, uint8_t, uint8_t);

void
vidless_dec_free(vidless_dec *);

#ifdef __cplusplus
}
#endif
#endif