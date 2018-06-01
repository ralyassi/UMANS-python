#include <costFunction/costFunction.h>

CostFunction::CostFunction(){
    agentId = 0;
    sigMovementCost = 1.0;
    lambdaMovementCost = 1.0;
}

float CostFunction::goalCost(){
    return 0.0;
}

float CostFunction::avoidanceCost(){
    return 0.0;
}

float CostFunction::totalCost(){
    return 0.0;
}
