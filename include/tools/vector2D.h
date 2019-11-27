/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

#ifndef LIB_VECTOR2D_H
#define LIB_VECTOR2D_H

#include <math.h>

class Vector2D {
 private:
  float x_;
  float y_;

 public:

  Vector2D() { 
    x_ = 0.0; 
    y_ = 0.0;
  }

  Vector2D(float xx, float yy) {
    x_ = xx;
    y_ = yy;
  }

  Vector2D(Vector2D * v) {
    this->x_ = v->x_;
    this->y_ = v->y_;
  }

  inline float magnitude() const { return sqrtf(x_ * x_ + y_ * y_); }

  inline float sqrMagnitude() const { return (float)(x_ * x_ + y_ * y_); }

  void normalize() { 
    float mag = magnitude();
	if(mag > 0){
	  x_ /= mag;
	  y_ /= mag;
	}
  }
  Vector2D getnormalized() const {
	  Vector2D Result(x_, y_);
	  Result.normalize();
	  return Result;
  }
  float dot(const Vector2D& v) const { return this->x_ * v.x_ + this->y_ * v.y_; }

  void set(float x, float y) {
    this->x_ = x;
    this->y_ = y;
  }

  void setX(float x) {
      this->x_ = x;
  }
  void setY(float y) {
      this->y_ = y;
  }

  inline float x() const{ return x_; }

  inline float y() const{ return y_; }

  Vector2D& operator+=(const Vector2D& rhs) {
	  x_ += rhs.x(); y_ += rhs.y();
	  return *this;
  }
  Vector2D& operator-=(const Vector2D& rhs) {
	  x_ -= rhs.x(); y_ -= rhs.y();
	  return *this;
  }
};

Vector2D operator-(Vector2D lhs, Vector2D rhs);
Vector2D operator+(Vector2D lhs, Vector2D rhs);
Vector2D operator*(float lhs, Vector2D rhs);
Vector2D operator*(Vector2D lhs, float rhs);
Vector2D operator/(Vector2D lhs, float rhs);
Vector2D operator-(Vector2D lhs);
double norm(Vector2D x);

inline Vector2D rotateCounterClockwise(const Vector2D& v, float radians)
{
	const double Cos = cos(radians), Sin = sin(radians);
	return Vector2D((float)(Cos*v.x() - Sin * v.y()), (float)(Sin*v.x() + Cos * v.y()));
}

inline Vector2D rotateCounterClockwiseAroundPoint(const Vector2D& v, const Vector2D& pivot, float radians)
{
	return pivot + rotateCounterClockwise(v - pivot, radians);
}

template<typename T>
T clamp(T v, T min, T max) {
	if (v < min) {
		return min;
	}
	if (v > max) {
		return max;
	}
	return v;
}

#endif // LIB_VECTOR2D_H
