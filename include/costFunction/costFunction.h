#ifndef LIB_COST_FUNCTION_H
#define LIB_COST_FUNCTION_H

#include <tools/vector2D.h>
#include <agent/agent.h>

class CostFunction
{
    public :
        CostFunction();

        unsigned int agentId;
        float sigMovementCost;
        float lambdaMovementCost;

        float goalCost();
        float avoidanceCost();
        float totalCost();
};

#endif //LIB_COST_FUNCTION_H
