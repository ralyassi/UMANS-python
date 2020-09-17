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

const ORCALibrary::Solution& ORCA::GetOrcaSolutionForAgent(Agent* agent, const WorldBase* world) const
{
	// check if the agent needs to run ORCA again
	const auto& cachedSolution = agent->GetOrcaSolution();
	if (cachedSolution.currentSimulationTime < world->GetCurrentTime())
	{
		// run ORCA and store the solution in the agent
		ORCALibrary::Solver solver;
		solver.solveOrcaProgram(*agent, timeHorizon, (float)world->GetCurrentTime(), world->GetDeltaTime(), agent->getNeighbors(), range_, agent->GetOrcaSolution());
	}

	// return the result
	return agent->GetOrcaSolution();
}

inline float getSignedDistanceToOrcaLine(const Vector2D& velocity, const ORCALibrary::Line& line)
{
	//return (line.point - velocity).dot(Vector2D(line.direction.y, -line.direction.x));

	const Vector2D& pMinV = line.point - velocity;
	return line.direction.x * pMinV.y - line.direction.y * pMinV.x;
}

float ORCA::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	const Vector2D& currentVelocity = agent->getVelocity();

	// compute or re-use the ORCA solution for this agent
	const auto& orcaSolution = GetOrcaSolutionForAgent(agent, world);

	if (orcaSolution.isFeasible)
	{
		// In this case, if the query velocity lies on the wrong side of any ORCA line, its cost is infinite.
		// Because the ORCA program is feasible, there should be at least one velocity for which this is not the case.
		for (const auto& orcaLine : orcaSolution.orcaLines)
		{
			if (getSignedDistanceToOrcaLine(velocity, orcaLine) > 0.0f)
				return MaxFloat;
		}

		// otherwise, this velocity is apparently allowed, and the cost is the difference to vPref
		return (velocity - agent->getPreferredVelocity()).magnitude();
	}
	else
	{
		// In this case, the ORCA program is infeasible, so any velocity lies on the wrong side of at least one ORCA line.
		// We should then look for the "least bad" velocity. The cost of a velocity is the largest of all signed line distances.
		float bestDistance = -MaxFloat;
		for (const auto& orcaLine : orcaSolution.orcaLines)
		{
			float distanceToOrcaLine = getSignedDistanceToOrcaLine(velocity, orcaLine);
			bestDistance = std::max(bestDistance, distanceToOrcaLine);
		}

		return bestDistance;
	}
}

Vector2D ORCA::GetGlobalMinimum(Agent* agent, const WorldBase* world) const
{
	// compute or re-use the ORCA solution for this agent
	const auto& orcaSolution = GetOrcaSolutionForAgent(agent, world);

	// return the optimal velocity that was computed by ORCA
	return orcaSolution.velocity;
}

void ORCA::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("timeHorizon", timeHorizon);
}