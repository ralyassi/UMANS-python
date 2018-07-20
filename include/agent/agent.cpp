#include <agent/agent.h>

Agent::Agent():
    position_(0.0, 0.0),
    velocity_(0.0, 0.0),
    next_velocity_(0.0, 0.0),
    goal_(0.0, 0.0)
{

}

void Agent::Update(double deltaTime)
{
  velocity_ = next_velocity_;
  // Fetch new next velocity from policy here ?
  next_velocity_.set(0, 0);
  position_.set(position_.x() + velocity_.x() * deltaTime, 
                position_.y() + velocity_.y() * deltaTime);
}

Vector2D Agent::getPosition() const
{
    return position_;
}

void Agent::setPosition(const Vector2D &position)
{
    position_ = position;
}

Vector2D Agent::getVelocity() const
{
    return velocity_;
}

void Agent::setVelocity(const Vector2D &velocity)
{
    velocity_ = velocity;
}

Vector2D Agent::getGoal() const
{
    return goal_;
}

void Agent::setGoal(const Vector2D &goal)
{
    goal_ = goal;
}

Vector2D Agent::getNextVelocity() const
{
  return next_velocity_;
}

void Agent::setNextVelocity(const Vector2D &nextVelocity)
{
  next_velocity_ = nextVelocity;
}


