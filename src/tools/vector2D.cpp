/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
*/


#include <tools/vector2D.h>


Vector2D operator-(const Vector2D& lhs, const Vector2D &rhs) {
	return Vector2D(lhs.x() - rhs.x(), lhs.y() - rhs.y());
}
Vector2D operator+(const Vector2D &lhs, const Vector2D &rhs) {
	return Vector2D(lhs.x() + rhs.x(), lhs.y() + rhs.y());
}
Vector2D operator*(const float lhs, const Vector2D &rhs) {
	return Vector2D(rhs.x() * lhs, rhs.y() * lhs);
}
Vector2D operator*(const Vector2D &lhs, const float rhs) {
	return rhs * lhs;
}
Vector2D operator/(const Vector2D &lhs, const float rhs) {
	return (1.f / rhs) * lhs;
}