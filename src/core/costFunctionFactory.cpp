#include "../include/core/costFunctionFactory.h"
#include "../include/CostFunctions/FOEAvoidance.h"
#include "../include/CostFunctions/GenericCost.h"
#include "../include/CostFunctions/goalReaching.h"
#include "../include/CostFunctions/socialforces.h"
#include "../include/CostFunctions/TtcaDca.h"
#include <iostream>
CostFunctionFactory::CostFunctionFactory()
{
}


CostFunctionFactory::~CostFunctionFactory()
{
}


std::shared_ptr<CostFunction> 
    CostFunctionFactory::CreateCostFunction(const std::string& name) {
    if (name == GenericCost().getName()) {
        return std::make_shared<GenericCost>();
    }
    if (name == FOEAvoidance().getName()) {
        return std::make_shared<FOEAvoidance>();
    }
    if (name == GenericCost().getName()) {
        return std::make_shared<GenericCost>();
    }
    if (name == GoalReaching().getName()) {
        return std::make_shared<GoalReaching>();
    }
    if (name == SocialForces().getName()) {
        return std::make_shared<SocialForces>();
    }
    if (name == TtcaDcaAvoidance().getName()) {
        return std::make_shared<TtcaDcaAvoidance>();
    }
    std::cerr << "The given cost function name does not exist" << std::endl;
    return nullptr;
}