/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include <tools/vector2D.h>
#include <core/policy.h>
#include <memory>
#include <random>

class WorldBase;

/**
 * Represents an agent, contains its position, speed and the policy to influence its motion.
 */
class Agent {
 private:
  Vector2D position_;
  Vector2D velocity_;
  Vector2D next_velocity_;
  Vector2D goal_;

  Vector2D velocity_without_forces_;
  Vector2D viewing_direction_;

  Vector2D contact_forces_;

  float radius_ = 0.24f;
  float preferred_speed_ = 1.4f;
  float max_speed_ = 1.8f;
  float max_acceleration_ = 0.5f;
  std::shared_ptr<Policy> policy_;

  size_t id_;
  std::string color_;

  NeighborList neighbors_;

  // Private constructor; only the world should create agents
  Agent();
  friend WorldBase;
  //friend std::unique_ptr<Agent> std::make_unique<Agent>(); //Spawn agents through this function in the world class
  void setID(size_t id); //the world sets the id

  // Random-number generation
  std::default_random_engine RNGengine_;

 public:

  /**
   * Performs a nearest-neighbor query for this agent, 
   * using the search radius specified in its cost functions.
   * The result is stored in a NeighborList object inside the agent.
   */
  void computeNeighbors(WorldBase* world);

  /**
   * Ask policy for new state and update next_velocity_ accordingly
   */
  void runPolicy(WorldBase* world);

  size_t getID() const { return id_; }
  
  inline const Vector2D& getPosition() const { return position_; }
  void setPosition(const Vector2D &position);

  inline const Vector2D& getVelocity() const { return velocity_; }

  inline float getPreferredSpeed() const { return preferred_speed_; };
  void setPreferredSpeed(float speed);

  inline float getMaximumSpeed() const { return max_speed_; };
  void setMaximumSpeed(float speed);

  inline float getMaximumAcceleration() const { return max_acceleration_; };
  void setMaximumAcceleration(float acc);

  inline const Vector2D& getGoal() const { return goal_; }
  void setGoal(const Vector2D &goal);

  inline const Vector2D& getViewingDirection() const { return viewing_direction_; }

  inline float getRadius() const { return radius_; }
  void setRadius(float radius) { radius_ = radius; }

  void setPolicy(std::shared_ptr<Policy> &policy);
  Policy* getPolicy() const;

  /**
   * Returns the (most recently computed) list of neighbors for this agent.
   */
  inline const NeighborList& getNeighbors() const { return neighbors_; }

  /**
   * Returns the neighbors that are within a given range of this agent.
   * This method uses the pre-computed list of neighbors and filters it.
   * The method does *not* perform a new nearest-neighbor query.
   */
  NeighborList getNeighborSubsetInRange(float range) const;

  Vector2D ComputePreferredVelocity() const;

  void computeContactForces(WorldBase* world);

  void updateVelocityAndPosition(float dt);

  float computeRandomNumber(float min, float max);
};

#endif //LIB_AGENT_H
