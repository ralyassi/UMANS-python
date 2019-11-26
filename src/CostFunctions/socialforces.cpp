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

#include <CostFunctions/socialforces.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

Vector2D SocialForces::ComputeForce(const Agent* agent, const WorldBase * world)
{
	const Vector2D& Goal = agent->getGoal();
	const Vector2D& AgentPos = agent->getPosition();
	float PreferedSpeed = agent->getPreferredSpeed();
	const Vector2D& CurrentVel = agent->getVelocity();

	const Vector2D& GoalAgent = Goal - AgentPos;
	const Vector2D& GoalDir = GoalAgent.getnormalized();

	const Vector2D& Attraction = -AttractionForceScale *(GoalDir*PreferedSpeed - CurrentVel);

	Vector2D Repulsion(0, 0);
	float dt = 1; 
	
	// for the repulsive force, sum up the forces imposed by all neighbors
	const auto& neighbors = GetNeighborsOfAgent(agent, world);
	for (const PhantomAgent& other : neighbors)
	{
		const Vector2D& R = other.position - AgentPos;
		float Vb = other.realAgent->getPreferredSpeed();
		const Vector2D& eb = (other.realAgent->getGoal() - other.position).getnormalized();

		float B = 0.5f*sqrtf(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) - pow(Vb*dt, 2));

		const Vector2D& DB = (1/(2*B))*(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) / (R.magnitude() * (R - Vb * dt*eb).magnitude()))*R;

		Repulsion += RepulsionForceScale * exp(-B/sigma) * DB;
	}

	return Attraction + Repulsion;
}

void SocialForces::parseParameters(const CostFunctionParameters & params)
{
	range_ = 100;
	CostFunction::parseParameters(params);
	params.ReadFloat("AtractionForce", AttractionForceScale);
	params.ReadFloat("RepulsionForce", RepulsionForceScale);
	params.ReadFloat("sigma", sigma);
}
