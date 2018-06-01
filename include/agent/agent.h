#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include <tools/vector2D.h>

class Agent
{
    public:
        Agent();
        ~Agent();
        Vector2D *position;
        Vector2D *velocity;
        Vector2D *goal;

        float radius;
        float preferedSpeed;
        float maxSpeed;

        void printPosition();
};

#endif //LIB_AGENT_H
