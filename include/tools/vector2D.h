#ifndef LIB_VECTOR2D_H
#define LIB_VECTOR2D_H

#include <math.h>

class Vector2D
{
 public :
  float x_;
  float y_;

  Vector2D(){ 
    x_ = 0.0; 
    y_ = 0.0;
  }

  Vector2D(float xx, float yy){
    x_ = xx;
    y_ = yy;
  }

  Vector2D(Vector2D * v){
    this->x_ = v->x_;
    this->y_ = v->y_;
  }

  float magnitude(){ return sqrt(x_ * x_ + y_ * y_); }

  float sqrMagnitude(){ return x_ * x_ + y_ * y_; }

  void normalize(){ 
    float mag = magnitude();
    x_ /= mag;
    y_ /= mag;
  }

  float dot(Vector2D * v){ return this->x_ * v->x_ + this->y_ * v->y_;}

  void set(float x_, float y_){
    this->x_ = x_;
    this->y_ = y_;
  }
};

#endif
