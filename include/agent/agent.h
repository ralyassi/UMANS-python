#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include <tools/vector2D.h>
#include <policy/Policy.h>

/**
 * Represents an agent, contains its position, speed and the policy to influence its motion.
 */
class Agent {
 private:
  Vector2D position_;
  Vector2D velocity_;
  Vector2D next_velocity_;
  Vector2D goal_;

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
  void runPolicy();

  Vector2D getPosition() const;
  void setPosition(const Vector2D &position);
  Vector2D getVelocity() const;
  void setVelocity(const Vector2D &velocity);
  Vector2D getGoal() const;
  void setGoal(const Vector2D &goal);
};

#endif //LIB_AGENT_H
