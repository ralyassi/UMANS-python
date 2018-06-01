#ifndef LIB_VECTOR2D_H
#define LIB_VECTOR2D_H

#include <math.h>

class Vector2D
{
    public :
        float x;
        float y;

        Vector2D(){ 
            x = 0.0; 
            y = 0.0;
        }

        Vector2D(float xx, float yy){
            x = xx;
            y = yy;
        }

        Vector2D(Vector2D * v){
            this->x = v->x;
            this->y = v->y;
        }

        float magnitude(){ return sqrt(x * x + y * y); }

        float sqrMagnitude(){ return x * x + y * y; }

        void normalize(){ 
            float mag = magnitude();
            x /= mag;
            y /= mag;
        }

        float dot(Vector2D * v){ return this->x * v->x + this->y * v->y;}

        void set(float x, float y){
            this->x = x;
            this->y = y;
        }
};

#endif
