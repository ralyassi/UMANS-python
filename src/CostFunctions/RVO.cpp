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

#include <CostFunctions/RVO.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include "core/costFunctionFactory.h"

using namespace std;

float RVO::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{ 
	// disallow high speeds
	if (velocity.magnitude() > agent->getMaximumSpeed())
		return MaxFloat;
	
	const float radius = agent->getRadius();
	const Vector2D& position = agent->getPosition();
	const Vector2D& RVOVelocity = 2 * velocity - agent->getVelocity();
	
	const Vector2D& vDiff = agent->ComputePreferredVelocity() - velocity;

	// compute the smallest time to collision among all neighboring agents
	float minTTC = ComputeTimeToFirstCollision(radius, position, RVOVelocity, agent->getNeighborSubsetInRange(range_));

	return w / minTTC * vDiff.magnitude();
}

void RVO::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("w", w);
}