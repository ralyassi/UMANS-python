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

float PowerLaw::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	float Cost = 0;
	
	const Vector2D& AgentPosition = agent->getPosition();
	const Vector2D& AgentVelocity = agent->getVelocity();
	float AgentRadius = agent->getRadius();

	const vector<PhantomAgent>& neighbors = world->getNeighboursOfAgent(agent->getID(), range_);
	for (const PhantomAgent& other : neighbors)
	{
		if (other.realAgent == agent)
			continue;

		const Vector2D& x = AgentPosition - other.position;
		const Vector2D& v = AgentVelocity - other.position;

		float R = other.realAgent->getRadius() + AgentRadius;
		float a = v.dot(v), b = -x.dot(v), c = x.dot(x) - R * R;
		float d = b * b - a * c;
		if (d <= 0)
			continue;

		float tau = (b - sqrt(d)) / a;
		if (tau < 0.001)
			continue;

		float E = exp(-tau / tau0) / (tau*tau);

		Cost += E;
	}

	return Cost;
}

Vector2D PowerLaw::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	Vector2D Gradient(0, 0);
	
	const Vector2D& AgentPosition = agent->getPosition();
	const Vector2D& AgentVelocity = agent->getVelocity();
	float AgentRadius = agent->getRadius();

	const vector<PhantomAgent>& neighbors = world->getNeighboursOfAgent(agent->getID(), range_);
	for (const PhantomAgent& other : neighbors)
	{
		if (other.realAgent == agent)
			continue;

		const Vector2D& x = AgentPosition - other.position;
		const Vector2D& v = AgentVelocity - other.position;

		float R = other.realAgent->getRadius() + AgentRadius;
		float a = v.dot(v), b = -x.dot(v), c = x.dot(x) - R * R;
		float d = b * b - a * c;
		if (d <= 0)
			continue;

		float tau = (b - sqrt(d)) / a;
		if (tau < 0.001)
			continue;

		float E = exp(-tau / tau0) / (tau*tau);

		Gradient += E / a * (2 / tau + 1 / tau0)*(v - (a*x + b * v) / sqrt(d));
	}

	return Gradient;
}

void PowerLaw::parseParameters(const CostFunctionParameters & params)
{
	range_ = 100;
	CostFunction::parseParameters(params);
	params.ReadFloat("tau0", tau0);
}
