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

#include <CostFunctions/ForceBasedFunction.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

float ForceBasedFunction::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	// For force-based methods, the cost value itself does not matter; only the gradient is relevant!
	// For completeness, though, we can define an artificial cost:
	// cost(v) = (v - currentVelocity) . F / m, where F is a method-specific force.
	const auto& force = ComputeForce(agent, world);
	return -1 * force.dot(velocity - agent->getVelocity()) / agentMass;
}

Vector2D ForceBasedFunction::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world) 
{
	return -1 * ComputeForce(agent, world);
}

Vector2D ForceBasedFunction::ComputeForce(const Agent* agent, const WorldBase * world)
{
	// attraction force to the goal
	const Vector2D& Attraction = ComputeAttractionForce(agent);

	// repulsive forces from neighbors
	Vector2D Repulsion(0, 0);
	const auto& neighbors = GetNeighborsOfAgent(agent, world);
	for (const PhantomAgent& other : neighbors)
		Repulsion += ComputeRepulsionForce(agent, other);

	return Attraction + Repulsion;
}

Vector2D ForceBasedFunction::ComputeAttractionForce(const Agent* agent) const
{
	return (agent->ComputePreferredVelocity() - agent->getVelocity()) / attraction_relaxationTime;
}

void ForceBasedFunction::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("attraction_relaxationTime", attraction_relaxationTime);
	params.ReadFloat("agentMass", agentMass);
}
