#include <agent/agent.h>

Agent::Agent():
    position_(0.0, 0.0),
    velocity_(0.0, 0.0),
    next_velocity_(0.0, 0.0),
    goal_(0.0, 0.0)
{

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


