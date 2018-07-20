#include <agent/agent.h>

int Agent::getId() const
{
    return id_;
}

void Agent::setId(int id)
{
    id_ = id;
}

float Agent::getRadius() const
{
    return radius_;
}

void Agent::setRadius(float radius)
{
    radius_ = radius;
}

float Agent::getPrefered_speed() const
{
    return prefered_speed_;
}

void Agent::setPrefered_speed(float prefered_speed)
{
    prefered_speed_ = prefered_speed;
}

float Agent::getMax_speed() const
{
    return max_speed_;
}

void Agent::setMax_speed(float max_speed)
{
    max_speed_ = max_speed;
}

Agent::GoalType Agent::getGoalType() const
{
    return goal_type_;
}

void Agent::setGoalType(const GoalType &goal_type)
{
    goal_type_ = goal_type;
}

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

void Agent::setPosition(float px, float py)
{
    position_ = Vector2D(px, py);
}

Vector2D Agent::getVelocity() const
{
    return velocity_;
}

void Agent::setVelocity(const Vector2D &velocity)
{
    velocity_ = velocity;
}

void Agent::setVelocity(float vx, float vy)
{
    velocity_ = Vector2D(vx, vy);
}

Vector2D Agent::getGoal() const
{
    return goal_;
}

void Agent::setGoal(const Vector2D &goal)
{
    goal_ = goal;
}

void Agent::setGoal(float gx, float gy)
{
    goal_ = Vector2D(gx, gy);
}


