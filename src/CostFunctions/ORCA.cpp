/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <CostFunctions/ORCA.h>
#include <core/worldBase.h>
#include "../3rd-party/ORCA/ORCASolver.h"

using namespace std;

float ORCA::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	// TODO: implement cost function for ORCA
	return 0;
}

Vector2D ORCA::GetGlobalMinimum(Agent* agent, const WorldBase* world) const
{
	ORCALibrary::ORCASolver solver;
	return solver.computeNewVelocity(*agent, timeHorizon, timeHorizon, world->GetDeltaTime(), agent->getNeighborSubsetInRange(range_));
}

void ORCA::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("timeHorizon", timeHorizon);
}