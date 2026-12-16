
#include <fstream>
#include <iostream>
#include <string>
#include "../src/vidless.h"

void
save_ppm(const std::string &file, int width, int height, const vidless::byte *img) {
	const vidless::byte *ptr;
	std::ofstream fp(file);
	fp << "P3\n" << width << " " << height << "\n255\n";

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			ptr = img + (y * width + x) * 3;
			fp << (int)ptr[0] << " " << (int)ptr[1] << " " << (int)ptr[2] << " ";
		}
	}
}

int main(int argc, char *argv[]) {
	if (argc != 3) {
		std::cout << "Usage: " << std::string(argv[0]) << " /path/to/frame0.ppm /path/to/frame1.ppm\n";
		return 1;
	}

	std::string f0(argv[1]), f1(argv[2]);
	std::ifstream fp(f0);
	std::ifstream fp1(f1);
	if (!fp) {
		return 1;
	} 
	if (!fp1) {
		return 1;
	} 

	std::string magic;
	size_t w, h, maxv;
	fp >> magic >> w >> h >> maxv;

	const size_t total = w * h * 3;
	vidless::byte *frame = new vidless::byte[total], *out = new vidless::byte[total];
	for (size_t i = 0; i < w * h * 3; i++) {
		size_t v;
		fp >> v;
		frame[i] = v;
	}

	fp.close();

	vidless::enc::arg arg0;
	arg0.width  = w;
	arg0.height = h;
	arg0.diff   = 0;
	arg0.mode   = vidless::fmt::RGB | vidless::step::BIT24;

	size_t size;
	auto *enc = new vidless::enc(arg0);
	enc->info();
	vidless::byte *bytes = enc->frame(frame, size);
	std::cout << "Packed size: " << size << "\n";
	
	// ----------------
	vidless::dec::arg arg1;
	arg1.width  = w;
	arg1.height = h;
	arg1.mode   = vidless::fmt::RGB | vidless::step::BIT24;
	arg1.surf   = out;
	auto *dec = new vidless::dec(arg1);
	dec->info();
	dec->frame(bytes, size);

	// ----------------
	fp1 >> magic >> w >> h >> maxv;
	for (size_t i = 0; i < w * h * 3; i++) {
		size_t v;
		fp1 >> v;
		frame[i] = v;
	}

	bytes = enc->frame(frame, size);
	std::cout << "Packed size: " << size << "\n";
	dec->frame(bytes, size);

	save_ppm("last_frame.ppm", w, h, out);
	delete[] frame;
	delete[] out;
	delete enc;
	delete dec;
}