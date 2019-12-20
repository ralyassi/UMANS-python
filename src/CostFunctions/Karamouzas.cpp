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

#include <CostFunctions/Karamouzas.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include "core/costFunctionFactory.h"

using namespace std;

float Karamouzas::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	const auto& neighbors = agent->getNeighborSubsetInRange(range_);
	const auto& prefVelocity = agent->ComputePreferredVelocity();
	
	// This collision-avoidance method has a dynamic angular range, so ignore velocities that are outside it
	if (angle(velocity, prefVelocity) > getMaxDeviationAngle(agent, prefVelocity, neighbors))
		return MaxFloat;
	
	// compute time to collision at this candidate velocity
	float TTC = ComputeTimeToFirstCollision(agent->getRadius(), agent->getPosition(), velocity, neighbors);

	// the cost is a weighted sum of factors:
	const auto& currentVelocity = agent->ComputePreferredVelocity();
	const float sMax = agent->getMaximumSpeed();

	float A = alpha * (1 - cosAngle(velocity, prefVelocity));
	float B = beta * abs(velocity.magnitude() - currentVelocity.magnitude()) / sMax;
	float C = gamma * (velocity - prefVelocity).magnitude() / (2 * sMax);
	float D = delta * (tMax - TTC) / tMax;

	return A + B + C + D;
}

float Karamouzas::getMaxDeviationAngle(const Agent* agent, const Vector2D& preferredVelocity, const NeighborList& neighbors) const
{
	// Piecewise linear function.
	
	// thresholds for time to collision
	const float tc_min = 2.5f;
	const float tc_mid = 6;
	const float tc_max = tMax;

	// thresholds for the result
	const float d_min = 0.1f; // theoretically 0, but we don't want to accidentally ignore the preferred velocity due to numerical errors
	const float d_mid = (float)(PI / 6.0f);
	const float d_max = (float)(PI / 2.0f);
	
	//return d_max;
	
	float TTC = ComputeTimeToFirstCollision(agent->getRadius(), agent->getPosition(), preferredVelocity, neighbors);
	
	if (TTC < 0)
		return d_max;

	if (TTC < tc_min)
		// quadratic decrease: from d_max at TTC = 0, to d_mid at TTC = tc_min
		return d_mid + pow((tc_min - TTC)/tc_min, 2) * (d_max - d_mid);

	if (TTC < tc_mid)
		return d_mid;

	// TTC >= tc_MAX
	return d_min;
}

void Karamouzas::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("alpha", alpha);
	params.ReadFloat("beta", beta);
	params.ReadFloat("gamma", gamma);
	params.ReadFloat("delta", delta);
	params.ReadFloat("t_max", tMax);
}