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

#include <CostFunctions/SocialForcesGoalReaching.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

const std::string SocialForcesGoalReaching::Name = "SocialForcesGoalReaching";

SocialForcesGoalReaching::SocialForcesGoalReaching() {
    name_ = "SocialForces";
}

SocialForcesGoalReaching::~SocialForcesGoalReaching() {

}

CostFunctionValues SocialForcesGoalReaching::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;
	const Vector2D& Goal = agent->getGoal();
	const Vector2D& AgentPos = agent->getPosition();
	float PreferredSpeed = agent->getPreferredSpeed();
	const Vector2D& CurrentVel = agent->getVelocity();

	const Vector2D& GoalAgent = Goal - AgentPos;
	const Vector2D& GoalDir = GoalAgent.getnormalized();

	const Vector2D& Attraction = (CurrentVel - GoalDir*PreferredSpeed);

	Result.Gradient = Attraction;
	Result.TotalCost = 0.5f*(CurrentVel - GoalDir * PreferredSpeed).sqrMagnitude();

	return Result;
}

void SocialForcesGoalReaching::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
}

REGISTER_COST_FUNCTION(SocialForcesGoalReaching)