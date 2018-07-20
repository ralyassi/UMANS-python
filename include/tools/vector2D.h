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

  inline float magnitude() const { return sqrt(x_ * x_ + y_ * y_); }

  inline float sqrMagnitude() const { return x_ * x_ + y_ * y_; }

  void normalize() { 
    float mag = magnitude();
    x_ /= mag;
    y_ /= mag;
  }

  float dot(Vector2D * v) { return this->x_ * v->x_ + this->y_ * v->y_;}

  void set(float x, float y) {
    this->x_ = x_;
    this->y_ = y_;
  }

  void setX(float x) {
      this->x_ = x;
  }
  void setY(float y) {
      this->y_ = y;
  }

  inline float x() const{ return x_; }

  inline float y() const{ return y_; }
};

#endif // LIB_VECTOR2D_H
