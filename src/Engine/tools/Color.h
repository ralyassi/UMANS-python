/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#ifndef COLOR_H
#define COLOR_H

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

#endif //COLOR_H