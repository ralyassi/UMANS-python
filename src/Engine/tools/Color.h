#pragma once

/// A simple wrapper for a color with R, G, B, and A components between 0 and 255.
struct Color
{
	/// The red component of this Color (range 0-255).
	unsigned short r;
	/// The green component of this Color (range 0-255).
	unsigned short g;
	/// The blue component of this Color (range 0-255).
	unsigned short b;
	/// The alpha component of this Color (range 0-255).
	unsigned short a;

	/// Default constructor for Color; creates the color black.
	Color() : r(0), g(0), b(0), a(255) {}

	/// Creates a Color with the given R, G, B, and A components.
	Color(unsigned short r, unsigned short g, unsigned short b, unsigned short a=255) : r(r), g(g), b(b), a(a) {}
};
