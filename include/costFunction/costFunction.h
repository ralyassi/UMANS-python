#ifndef LIB_COST_FUNCTION_H
#define LIB_COST_FUNCTION_H

#include <tools/vector2D.h>
//#include <agent/agent.h>
//#include <world/world.h>

class World;
class Agent;

struct CostFunctionValues {
	float TotalCost;
	Vector2D Gradient;
};

class CostFunction  {
 private:
  //unsigned int agentId_;
  //float sigMovementCost_;
  //float lambdaMovementCost_;
  //World* world_;
  
 public:
  CostFunction();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, World * world) = 0;

  virtual ~CostFunction();
  //float goalCost();
  //float avoidanceCost();
  //float totalCost();
};

#endif //LIB_COST_FUNCTION_H
