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


#include <tools/Matrix.h>


Matrix Matrix::transpose() {
	return Matrix(a11_, a21_, a12_, a22_);
}

float Matrix::determinant() {
	return a11_ * a22_ - a21_ * a12_;
}

Matrix operator+(const Matrix& lhs, const Matrix &rhs) {
	return Matrix(lhs.a11() + rhs.a11(), 
				  lhs.a12() + rhs.a21(),
				  lhs.a21() + rhs.a21(),
				  lhs.a22() + rhs.a22());
}

Matrix operator-(const Matrix& lhs, const Matrix &rhs) {
	return Matrix(lhs.a11() - rhs.a11(),
				  lhs.a12() - rhs.a21(),
				  lhs.a21() - rhs.a21(),
				  lhs.a22() - rhs.a22());
}

Matrix operator*(const Matrix& lhs, const Matrix &rhs) {
	return Matrix(lhs.a11()*rhs.a11() + lhs.a12() * rhs.a21(),
				  lhs.a11()*rhs.a12() + lhs.a12() * rhs.a22(),
				  lhs.a21()*rhs.a11() + lhs.a22() * rhs.a21(),
				  lhs.a21()*rhs.a12() + lhs.a22() * rhs.a22());
}

Matrix operator*(const float& lhs, const Matrix &rhs) {
	return Matrix(lhs*rhs.a11(), lhs*rhs.a12(), lhs*rhs.a21(), lhs*rhs.a22());
}

Matrix operator*(const Matrix& lhs, const float &rhs) {
	return rhs * lhs;
}

Vector2D operator*(const Matrix& lhs, const Vector2D &rhs) {
	return Vector2D(lhs.a11()*rhs.x() + lhs.a12()*rhs.y(), lhs.a21()*rhs.x() + lhs.a22()*rhs.y());
}

Matrix outerProduct(const Vector2D& lhs, const Vector2D& rhs) {
	return Matrix(lhs.x()*rhs.x(), lhs.x()*rhs.y(), lhs.y()*rhs.x(), lhs.y()*rhs.y());
}
