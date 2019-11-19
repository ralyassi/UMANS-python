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

#include <CostFunctions/PowerLaw.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include <tools/Matrix.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>
using namespace std;

Vector2D PowerLaw::ComputeForce(const Agent* agent, const WorldBase * world) const
{
	Vector2D Result(0, 0);
	
	const Vector2D& AgentPosition = agent->getPosition();
	const Vector2D& AgentVelocity = agent->getVelocity();
	float AgentRadius = agent->getRadius();

	const vector<PhantomAgent>& neighbors = world->getNeighboursOfAgent(agent->getID(), range_);
	for (const PhantomAgent& other : neighbors)
	{
		// We have a separate function for computing the time to collision.
		// But in this case, we need the individual components hidden inside that function, 
		// so we have to re-do part of the work.

		float tau = ComputeTimeToCollision(
			AgentRadius, AgentPosition, AgentVelocity, 
			other.realAgent->getRadius(), other.position, other.velocity);

		if (tau < 0.001)
			continue;

		// Source: https://journals.aps.org/prl/supplemental/10.1103/PhysRevLett.113.238701/prl_supplemental.pdf
		
		float R = other.realAgent->getRadius() + AgentRadius;
		const Vector2D& x = AgentPosition - other.position;
		const Vector2D& v = AgentVelocity - other.velocity;
		float vDotV = v.dot(v);
		float xDotX = x.dot(x);
		float xDotV = x.dot(v);
		
		float component1 = -(k * exp(-tau / tau0)) / (vDotV * tau*tau) * (2 / tau + 1 / tau0);
		Vector2D component2 = v - (vDotV * x - xDotV * v) / sqrt(xDotV * xDotV - vDotV * (xDotV - R * R));

		Result += component1 * component2;
	}

	return Result;
}

void PowerLaw::parseParameters(const CostFunctionParameters & params)
{
	range_ = 100;
	CostFunction::parseParameters(params);
	params.ReadFloat("k", k);
	params.ReadFloat("tau0", tau0);
}
