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

#ifndef LIB_MATRIX_H
#define LIB_MATRIX_H

#include <math.h>
#include <tools/vector2D.h>

class Matrix {
 private:
  float a11_;
  float a12_;
  float a21_;
  float a22_;

 public:

  Matrix() {
    a11_ = 0.0; 
    a12_ = 0.0;
	a21_ = 0.0;
	a22_ = 0.0;
  }

  Matrix(float a11, float a12, float a21, float a22) {
    a11_ = a11;
    a12_ = a12;
	a21_ = a21;
	a22_ = a22;
  }

  Matrix(Matrix * m) {
    this->a11_ = m->a11_;
    this->a12_ = m->a12_;
	this->a21_ = m->a21_;
	this->a22_ = m->a22_;
  }

  Matrix(Vector2D v1, Vector2D v2) {
	  a11_ = v1.x();
	  a21_ = v1.y();
	  a12_ = v2.x();
	  a22_ = v2.y();
  }

  Matrix transpose();

  float determinant();

  float a11() const { return a11_; }
  float a12() const { return a12_; }
  float a21() const { return a21_; }
  float a22() const { return a22_; }

};

//Add Matrix product operators
Matrix operator+(const Matrix& lhs, const Matrix &rhs);
Matrix operator-(const Matrix& lhs, const Matrix &rhs);
Matrix operator*(const Matrix& lhs, const Matrix &rhs);
Matrix operator*(const float& lhs, const Matrix &rhs);
Matrix operator*(const Matrix& lhs, const float &rhs);
Vector2D operator*(const Matrix& lhs, const Vector2D &rhs);
Matrix outerProduct(const Vector2D& lhs, const Vector2D& rhs);

#endif // LIB_MATRIX_H
