/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
*/

#include <core/agent.h>

Agent::Agent():
    position_(0.0, 0.0),
    velocity_(0.0, 0.0),
    next_velocity_(0.0, 0.0),
    goal_(0.0, 0.0)
{

}

void Agent::runPolicy(World* world)
{
  next_velocity_ = policy_.getNewVelocity(this, world);
}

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

Vector2D Agent::getNextVelocity() const
{
  return next_velocity_;
}

void Agent::setNextVelocity(const Vector2D &nextVelocity)
{
  next_velocity_ = nextVelocity;
}



