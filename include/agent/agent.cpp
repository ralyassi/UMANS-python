#include <agent/agent.h>

Agent::Agent() {
  position_ = new Vector2D(0.0,0.0);
  velocity_ = new Vector2D(0.0,0.0);
  goal_ = new Vector2D(0.0,0.0);
}

Agent::~Agent() {
  delete position_;
  delete velocity_;
  delete goal_;
}

void Agent::printPosition() {
  position_->set(10,100);
  
  std::cout << position_->getX() << " " << position_->getY() << std::endl;
  Vector2D *v = new Vector2D(position_);
  v->normalize();
  std::cout << v->getX() << " " << v->getY() << std::endl;
  std::cout << position_->dot(v) << std::endl;

  position_->set(0,0);
}
