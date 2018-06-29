#include <agent/agent.h>

Agent::Agent():
  position_(0.0, 0.0),
  velocity_(0.0, 0.0),
  next_velocity_(0.0, 0.0),
  goal_(0.0, 0.0)
{
}

void Agent::printPosition(){
  position_->set(10,100);
  
  std::cout << position_->getX() << " " << position_->getY() << std::endl;
  Vector2D *v = new Vector2D(position_);
  v->normalize();
  std::cout << v->getX() << " " << v->getY() << std::endl;
  std::cout << position_->dot(v) << std::endl;

  position_->set(0,0);
}
