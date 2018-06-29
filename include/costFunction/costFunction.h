#ifndef LIB_COST_FUNCTION_H
#define LIB_COST_FUNCTION_H

#include <tools/vector2D.h>
#include <agent/agent.h>
#include <world/world.h>

class CostFunction
{
 private:
  unsigned int agentId_;
  float sigMovementCost_;
  float lambdaMovementCost_;
  World* world_;
  
 public:
  CostFunction();

  float goalCost();
  float avoidanceCost();
  float totalCost();
};

#endif //LIB_COST_FUNCTION_H
