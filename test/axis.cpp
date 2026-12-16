
#include <iostream>
#include "../src/vidless.h"
#include "../src/axis.h"

int
main(int argc, char *argv[]) {
	uint32_t buff = 0;
	vidless::byte *ptr = reinterpret_cast<vidless::byte *>(&buff);

	// 8bit X axis
	{
		auto xy = vidless::axis(5, vidless::axis::type::X);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}

	// 8bit Y axis
	{
		auto xy = vidless::axis(5, vidless::axis::type::Y);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}

	// 16bit X axis
	{
		auto xy = vidless::axis(4096, vidless::axis::type::X);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}

	// 16bit Y axis
	{
		auto xy = vidless::axis(4096, vidless::axis::type::Y);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}

	// 24bit X axis
	{
		auto xy = vidless::axis(10000, vidless::axis::type::X);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}

	// 24bit Y axis
	{
		auto xy = vidless::axis(10000, vidless::axis::type::Y);
		vidless::axis cpy;
		size_t out = xy.enc(ptr) * 8;
		size_t in  = cpy.dec(ptr) * 8;
		std::cout << "Out/In: " << out << "bit / " << in << "bit\n";
		cpy.info();
		std::cout << "\n" << (vidless::axis::is_it(ptr) ? "Axis ok\n" : "");
		buff = 0;
	}
}