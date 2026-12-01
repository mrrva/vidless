
#ifndef VIDLES_PAL_H
#define VIDLES_PAL_H

#include <algorithm>
#include <array>
#include "err.h"

namespace vidless {
namespace pal {

constexpr size_t total = 93;
constexpr std::array<uint16_t, total> colors = {
	//....
};

constexpr uint8_t
id(uint16_t rgb) {
	auto it = std::lower_bound(colors.begin(), colors.end(), rgb);
	return it == colors.end() ? total : std::distance(colors.begin(), it);
}

constexpr uint16_t
rgb(uint8_t id) {
	return id >= total ? 0 : colors[id];
}

}
}

#endif