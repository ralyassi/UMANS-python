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

#include <CostFunctions/directionalGoalReaching.h>
#include <core/agent.h>
#include "core/costFunctionFactory.h"

#include <iostream>
using namespace std;

const std::string DirGoalReaching::Name = "DirectionalGoalReaching";

DirGoalReaching::DirGoalReaching() {
    name_ = "DirectionalGoalReaching";
}

DirGoalReaching::~DirGoalReaching() {

}

CostFunctionValues DirGoalReaching::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;
	const Vector2D& Goal = agent->getGoal();
	const Vector2D& AgentVelocity = agent->getVelocity();

	float Speed = agent->getPreferredSpeed();
	Vector2D DesiredVelocity = Goal.getnormalized() * Speed;

	const Vector2D& Delta = AgentVelocity - DesiredVelocity;
	Result.Gradient = coefficient_ * Delta;
	Result.TotalCost = 0.5f*(Delta.sqrMagnitude());

	return Result;
}


void DirGoalReaching::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
}


REGISTER_COST_FUNCTION(DirGoalReaching);