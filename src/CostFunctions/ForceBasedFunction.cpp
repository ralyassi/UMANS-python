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

float ForceBasedFunction::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	// For force-based methods, the cost value itself does not matter; only the gradient is relevant!
	// For completeness, though, we can define an artificial cost:
	// cost(v) = (v - currentVelocity) . F / m, where F is a method-specific force.
	const auto& force = ComputeForce(agent, world);
	return -1 * force.dot(velocity - agent->getVelocity()) / agentMass;
}

Vector2D ForceBasedFunction::GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	return -1 * ComputeForce(agent, world);
}

void ForceBasedFunction::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("agentMass", agentMass);
}
