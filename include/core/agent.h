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

#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include "tools/vector2D.h"
#include "core/policy.h"

class Agent {
public:
  enum GoalType {eGoalDir, eGoalLoc};
 private:
  Vector2D position_;
  Vector2D velocity_;
  Vector2D next_velocity_;
  Vector2D goal_;
  GoalType goal_type_;

  float radius_;
  float prefered_speed_;
  float max_speed_;
  Policy policy_;

  int id_;
  std::string color_;

 public:
  Agent();

    /**
     * Ask policy for new state and update next_velocity_ accordingly
     */
    void runPolicy(World* world);


  /*
   * Setter Methods
   */
  Vector2D getPosition() const;
  Vector2D getVelocity() const;
  Vector2D getGoal() const;
  int getId() const;
  float getRadius() const;
  float getPreferdSpeed() { return prefered_speed_; };
  float getMax_speed() const;

  /*
   * Getter Methods
   */
  void setPosition(const Vector2D &position);
  void setPosition(float px, float py);
  void setVelocity(const Vector2D &velocity);
  void setVelocity(float vx, float vy);
  void setGoal(const Vector2D &goal);
  void setGoal(float gx, float gy);
  Vector2D getNextVelocity() const;
  void setNextVelocity(const Vector2D &nextVelocity);
  void setId(int id);
  void setRadius(float radius);
  void setPrefered_speed(float prefered_speed);
  void setMax_speed(float max_speed);
  GoalType getGoalType() const;
  void setGoalType(const GoalType&goal_type);
};

#endif //LIB_AGENT_H
