#ifndef LIB_AGENT_H
#define LIB_AGENT_H

#include <iostream>
#include <tools/vector2D.h>
#include <policy/Policy.h>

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
  void getNewVelocity();

  /**
   * Updates the velocity and position of the agent
   */
  void Update();

  /*
   * Setter Methods
   */
  Vector2D getPosition() const;
  Vector2D getVelocity() const;
  Vector2D getGoal() const;
  int getId() const;
  float getRadius() const;
  float getPrefered_speed() const;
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
  void setId(int id);
  void setRadius(float radius);
  void setPrefered_speed(float prefered_speed);
  void setMax_speed(float max_speed);
  GoalType getGoalType() const;
  void setGoalType(const GoalType&goal_type);
};

#endif //LIB_AGENT_H
