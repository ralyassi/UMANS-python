#include <agent/agent.h>

Agent::Agent(){
  position_ = new Vector2D(0.0,0.0);
  velocity_ = new Vector2D(0.0,0.0);
  goal_ = new Vector2D(0.0,0.0);
}

Agent::~Agent(){
  delete position_;
  delete velocity_;
  delete goal_;
}

void Agent::printPosition(){
  position->set(10,100);
  
  std::cout << position->x << " " << position->y << std::endl;
  Vector2D *v = new Vector2D(position);
  v->normalize();
  std::cout << v->x << " " << v->y << std::endl;
  std::cout << position->dot(v) << std::endl;

  position->set(0,0);
}
