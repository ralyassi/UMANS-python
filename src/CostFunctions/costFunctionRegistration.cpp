
#include "core/costFunctionFactory.h"
#include "CostFunctions/costFunctionRegistration.h"
#include "CostFunctions/directionalGoalReaching.h"
#include "CostFunctions/FOEAvoidance.h"
#include "CostFunctions/GenericCost.h"
#include "CostFunctions/goalReaching.h"
#include "CostFunctions/Karamouzas.h"
#include "CostFunctions/Moussaid.h"
#include "CostFunctions/Paris.h"
#include "CostFunctions/PLEdestrians.h"
#include "CostFunctions/PowerLaw.h"
#include "CostFunctions/RandomFunction.h"
#include "CostFunctions/RVO.h"
#include "CostFunctions/socialforces.h"
#include "CostFunctions/SocialForcesAvoidance.h"
#include "CostFunctions/SocialForcesGoalReaching.h"
#include "CostFunctions/TtcaDca.h"
#include "CostFunctions/VanToll.h"

bool registered = false;
void RegisterCostFunctions()
{
	if (registered)
		return;

	registered = true;

	REGISTER_COST_FUNCTION(DirGoalReaching);
	REGISTER_COST_FUNCTION(FOEAvoidance);
	REGISTER_COST_FUNCTION(GenericCost);
	REGISTER_COST_FUNCTION(GoalReaching);
	REGISTER_COST_FUNCTION(Karamouzas);
	REGISTER_COST_FUNCTION(Moussaid);
	REGISTER_COST_FUNCTION(PowerLaw);
	REGISTER_COST_FUNCTION(RandomFunction);
	REGISTER_COST_FUNCTION(SocialForces);
	REGISTER_COST_FUNCTION(SocialForcesAvoidance);
	REGISTER_COST_FUNCTION(SocialForcesGoalReaching);
	REGISTER_COST_FUNCTION(TtcaDca);
	REGISTER_COST_FUNCTION(RVO);
	REGISTER_COST_FUNCTION(Paris);
	REGISTER_COST_FUNCTION(PLEdestrians);
	REGISTER_COST_FUNCTION(VanToll);
}