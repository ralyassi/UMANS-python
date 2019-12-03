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

#include <CostFunctions/PLEdestrians.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include "core/costFunctionFactory.h"

using namespace std;

float PLEdestrians::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	float ttc = ComputeTimeToFirstCollision(agent->getRadius(), agent->getPosition(), velocity, agent->getNeighborSubsetInRange(range_));
	if (ttc < t_min)
		return MaxFloat;

	return t_max * (w_a + w_b * velocity.sqrMagnitude())
		+ 2 * (agent->getGoal() - agent->getPosition() - t_max * velocity).magnitude() * sqrt(w_a*w_b);
}

void PLEdestrians::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("w_a", w_a);
	params.ReadFloat("w_b", w_b);
	params.ReadFloat("t_min", t_min);
	params.ReadFloat("t_max", t_max);
}