#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include <tools/vector2D.h>

class Agent
{
 private:
  Vector2D *position_;
  Vector2D *velocity_;
  Vector2D *goal_;

  float radius_;
  float preferedSpeed_;
  float maxSpeed_;
  
 public:
  Agent();
  ~Agent();

  void printPosition();
};

#endif //LIB_AGENT_H
