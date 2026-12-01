
#include <iostream>
#include "../src/vidless.h"
#include "../src/rgb.h"

int
main(int argc, char *argv[]) {
	uint32_t buff = 0;
	vidless::byte *ptr = reinterpret_cast<vidless::byte *>(&buff);
	vidless::rgb rgb(255, 255, 255, vidless::rgb::type::LINE);

	// 8bit pal line

	// 16bit pal line

	// 24bits line
	{
		vidless::rgb b24 = rgb;
		vidless::rgb cpy;
		b24.x_pp();
		b24.x_pp();
		b24.x_pp();
		size_t out = b24.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
	}

	std::cout << "\n";
	buff = 0;

	// 32bits line
	{
		vidless::rgb b32 = rgb;
		vidless::rgb cpy;
		for (size_t i = 0; i < 128; i++) {
			b32.x_pp();
		}

		size_t out = b32.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
	}

	rgb = vidless::rgb(255, 255, 255, vidless::rgb::type::RECT);
	std::cout << "\n";
	buff = 0;

	// 24bits rect
	{
		vidless::rgb b24 = rgb;
		vidless::rgb cpy;
		b24.x_pp();
		b24.y_pp();
		size_t out = b24.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
	}

	std::cout << "\n";
	buff = 0;

	// 32bits rect
	{
		vidless::rgb b32 = rgb;
		vidless::rgb cpy;
		for (size_t i = 0; i < 127; i++) {
			b32.x_pp();
		}
		for (size_t i = 0; i < 127; i++) {
			b32.y_pp();
		}
		size_t out = b32.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
	}

	std::cout << "\n";
	buff = 0;

	// 40bits rect
	{
		vidless::rgb b40 = rgb;
		vidless::rgb cpy;
		for (size_t i = 0; i < 1000; i++) {
			b40.x_pp();
		}
		for (size_t i = 0; i < 1000; i++) {
			b40.y_pp();
		}
		size_t out = b40.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
	}
}