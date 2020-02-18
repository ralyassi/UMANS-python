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
	const Vector2D& currentVelocity = agent->getVelocity();

	// check if the agent needs to run ORCA again
	if (agent->GetOrcaLines().empty())
		agent->ComputeOrcaSolution(timeHorizon, world->GetDeltaTime(), agent->getNeighborSubsetInRange(range_));

	// get the result of the ORCA program
	const auto& orcaLines = agent->GetOrcaLines();
	const bool orcaFeasible = agent->IsOrcaFeasible();

	if (orcaFeasible)
	{
		// In this case, if the query velocity lies on the wrong side of any ORCA line, its cost is infinite.
		// Because the ORCA program is feasible, there should be at least one velocity for which this is not the case.
		for (const auto& orcaLine : orcaLines)
		{
			float distanceToOrcaLine = (velocity - currentVelocity - 0.5f*orcaLine.point).dot(orcaLine.direction);
			if (distanceToOrcaLine < 0)
				return MaxFloat;
		}

		// otherwise, this velocity is apparently allowed, and the cost is the difference to vPref
		return (velocity - agent->getPreferredVelocity()).magnitude();
	}
	else
	{
		// In this case, the ORCA program is infeasible, so any velocity lies on the wrong side of at least one ORCA line.
		// We should then look for the "least bad" velocity. The cost of a velocity is the largest of all line distances (= the max of all negative numbers).
		float bestDistance = -MaxFloat;
		for (const auto& orcaLine : orcaLines)
		{
			float distanceToOrcaLine = (velocity - currentVelocity - 0.5f*orcaLine.point).dot(orcaLine.direction);
			bestDistance = std::max(bestDistance, distanceToOrcaLine);
		}

		return bestDistance;
	}
}

Vector2D ORCA::GetGlobalMinimum(Agent* agent, const WorldBase* world) const
{
	// check if the agent needs to run ORCA again
	if (agent->GetOrcaLines().empty())
		agent->ComputeOrcaSolution(timeHorizon, world->GetDeltaTime(), agent->getNeighborSubsetInRange(range_));

	// return the solution that was computed by ORCA
	return agent->GetOrcaResult();
}

void ORCA::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("timeHorizon", timeHorizon);
}