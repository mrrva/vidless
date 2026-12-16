<div align="center"><pre align="center" style="font-size:10px;">
 _____ _   _ __                
|  |  |_|_| |  |   ___ ___ ___ 
|  |  | | . |  |__| -_|_ -|_ -|
 \___/|_|___|_____|___|___|___|
&nbsp;
Video codec for low-latency streaming
</pre></div>
<p align="center">
	<a href="https://github.com/mrrva/vidless/releases">Releases</a> | 
	<a href="./docs/">Docs</a> | 
	<a href="./examples/">Examples</a> | 
  <a href="https://github.com/DeskX11/DeskX">DeskX</a>
<p>

# About
Vidless is a codec written specifically for the [DeskX](https://github.com/DeskX11/DeskX) RDP project. Its goal is to minimize redundant data between consecutive frames and achieve the smallest possible encoded message size, accepting some loss in quality. Since all the RDP tools I tested phase suffered from performance issues (lags, latancy), I decided to build my own solution featuring a custom streaming compression algorithm. I wrote the entire project myself over the course of a few evenings without using any AI tools, and that is how it will remain moving forward.

# API
The API has been designed to be as simple as possible; a brief example is provided below, demonstrating how easy it is to get started with it in C++. C-lang API is also available for integration with other programming languages. You can see examples at the [link](./examples/).
```cpp
// Encoder call example
vidless::enc::arg arg;
arg.width  = screen_width;
arg.height = screen_height;
arg.diff   = compr_lvl; // from 0 to 255
arg.mode   = vidless::fmt::RGB | vidless::step::BIT24;
auto *enc  = new vidless::enc(arg);
vidless::byte *msg = enc->frame(img, size);
```
```cpp
// Decoder call example
vidless::dec::arg arg;
arg.width  = screen_width;
arg.height = screen_height;
arg.mode   = vidless::fmt::RGB | vidless::step::BIT24;
arg.surf   = pointer_to_screen_buffer; 
auto *dec  = new vidless::dec(arg);
dec->frame(msg, size);
```

# Features
You can find a full description of how the algorithm works in the [docs](./examples/).

The codec uses a `12-bit` color palette, with 4 bits per color.

The codec allows for the specification of a color deviation (`compression level`), which determines the allowable difference between the colors of the pixels being encoded. A higher value—ranging from `0 to 255` — means that a greater number of pixels, even if they deviate by up to that specified amount, can be treated as the same color. This reduces the size of the encoded data, but it also lowers the image quality.

There are three types of objects in the codec: rectangle, line, and axis. Details:
* <i><b>Rectangle</b></i> – encodes an area with a specified color along the X and Y axes; one such block can occupy `24`, `32`, or `40` bits, depending on the size of the area being encoded. This object can also encode a line along the `Y-axis`.
* <i><b>Line</b></i> – encodes a line along the `X-axi`s and can occupy `8`, `16`, `24`, or `32` bits, depending on the length of the line or the color being encoded (i.e., whether the color is present in the color palette).
* <i><b>Axis</b></i> – encodes a shift in the origin point for a frame. This is used in the second and subsequent frames. The codec determines how the current frame has changed relative to the previous one and encodes the shift, avoiding the need to redraw areas that remain the same.

# Example of compression
<p align="center"><img src="/docs/example.png"></p>

