/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
*/

#include <CostFunctions/SocialForcesAvoidance.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

const std::string SocialForcesAvoidance::Name = "SocialForcesAvoidance";

SocialForcesAvoidance::SocialForcesAvoidance() {
    name_ = "SocialForces";
}

SocialForcesAvoidance::~SocialForcesAvoidance() {

}

CostFunctionValues SocialForcesAvoidance::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;
	const Vector2D& AgentPos = agent->getPosition();

	const vector<PhantomAgent> Neighbors = world->getNeighboursOfAgent(agent->getID(), 2);
	
	Vector2D Repulsion(0, 0); float TotalCost = 0;
	float dt = world->getDeltaTime();
	for (const PhantomAgent& other : Neighbors) {
		if (other.realAgent == agent) {
			continue;
		}
		const Vector2D& R = other.position - AgentPos;
		float Vb = other.realAgent->getPreferredSpeed();
		const Vector2D& eb = (other.realAgent->getGoal() - other.position).getnormalized();

		float B = 0.5f*sqrtf(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) - pow(Vb*dt, 2));
		if (B == 0) {
			continue;
		}

		//Vector2D DB = (1/(2*B))*(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) / (R.magnitude() * (R - Vb * dt*eb).magnitude()))*R;
		Vector2D DB = -(1 / (4 * B))*(R.magnitude() + (R - Vb*dt*eb).magnitude())*(R.getnormalized() + (R		 - Vb * dt*eb).getnormalized());

		Repulsion += -exp(-B/sigma) * DB/sigma;
		TotalCost += exp(-B/sigma);
	}

	Result.Gradient = Repulsion;
	Result.TotalCost = TotalCost;
//	cout << Result.Gradient.x() << " " << Result.Gradient.y() << endl;

	return Result;
}

void SocialForcesAvoidance::parseParameters(tinyxml2::XMLElement * v)
{
	CostFunction::parseParameters(v);
	float val;
	if (v->QueryFloatAttribute("sigma", &val) == tinyxml2::XML_SUCCESS) {
		sigma = val;
	}
}

REGISTER_COST_FUNCTION(SocialForcesAvoidance)