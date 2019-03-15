#include "core/costFunctionFactory.h"
#include "CostFunctions/FOEAvoidance.h"
#include "CostFunctions/GenericCost.h"
#include "CostFunctions/goalReaching.h"
#include "CostFunctions/socialforces.h"
#include "CostFunctions/SocialForcesAvoidance.h"
#include "CostFunctions/SocialForcesGoalReaching.h"
#include "CostFunctions/TtcaDca.h"
#include "CostFunctions/RandomFunction.h"
#include "CostFunctions/PowerLaw.h"
#include "CostFunctions/directionalGoalReaching.h"
#include <iostream>
CostFunctionFactory::CostFunctionFactory()
{
}


CostFunctionFactory::~CostFunctionFactory()
{
}


std::shared_ptr<CostFunction> 
    CostFunctionFactory::CreateCostFunction(const std::string& name) {
    if (name == GenericCost::Name) {
        return std::make_shared<GenericCost>();
    }
    if (name == FOEAvoidance::Name) {
        return std::make_shared<FOEAvoidance>();
    }
    if (name == GoalReaching::Name) {
        return std::make_shared<GoalReaching>();
    }
    if (name == SocialForces::Name) {
        return std::make_shared<SocialForces>();
    }
	if (name == SocialForcesAvoidance::Name) {
		return std::make_shared<SocialForcesAvoidance>();
	}
	if (name == SocialForcesGoalReaching::Name) {
		return std::make_shared<SocialForcesGoalReaching>();
	}
    if (name == TtcaDca::Name) {
        return std::make_shared<TtcaDca>();
    }
	if (name == RandomFunction::Name) {
		return std::make_shared<RandomFunction>();
	}
	if (name == PowerLaw::Name) {
		return std::make_shared<PowerLaw>();
	}
	if (name == DirGoalReaching::Name) {
		return std::make_shared<DirGoalReaching>();
	}
    std::cerr << "The given cost function name does not exist" << std::endl;
    return nullptr;
}
