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

#include <CostFunctions/socialforces.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

const std::string SocialForces::Name = "SocialForces";

SocialForces::SocialForces() {
    name_ = "SocialForces";
}

SocialForces::~SocialForces() {

}

CostFunctionValues SocialForces::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;

	const Vector2D& Goal = agent->getGoal();
	const Vector2D& AgentPos = agent->getPosition();
	float PreferedSpeed = agent->getPreferredSpeed();
	const Vector2D& CurrentVel = agent->getVelocity();

	const Vector2D& GoalAgent = Goal - AgentPos;
	const Vector2D& GoalDir = GoalAgent.getnormalized();

	const Vector2D& Atraction = -AtractorForce*(GoalDir*PreferedSpeed - CurrentVel);

	const vector<PhantomAgent> Neighbors = world->getNeighboursOfAgent(agent->getID(), 100);
	
	Vector2D Repulsion(0, 0);
	float dt = 1;
	for (const PhantomAgent& other : Neighbors) {
		if (other.realAgent == agent) {
			continue;
		}
		const Vector2D& R = other.position - AgentPos;
		float Vb = other.realAgent->getPreferredSpeed();
		const Vector2D& eb = (other.realAgent->getGoal() - other.position).getnormalized();

		float B = 0.5f*sqrtf(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) - pow(Vb*dt, 2));

		const Vector2D& DB = (1/(2*B))*(pow(R.magnitude() + (R - Vb * dt*eb).magnitude(), 2) / (R.magnitude() * (R - Vb * dt*eb).magnitude()))*R;

		Repulsion += RepulsionForce*exp(-B) * DB;
	}

	Result.Gradient = Atraction + Repulsion;
//	cout << Result.Gradient.x() << " " << Result.Gradient.y() << endl;

	return Result;
}

void SocialForces::parseParameters(tinyxml2::XMLElement * v)
{
	CostFunction::parseParameters(v);
}

REGISTER_COST_FUNCTION(SocialForces)


/*
class AngryCostFunction : public CostFunction {
public:
	const static std::string GetName() { return "Angry"; }
	CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world) override {
		std::cerr << "Angry" << std::endl;
		return CostFunctionValues();
	}
	void parseParameters(tinyxml2::XMLElement*  v) override {
		CostFunction::parseParameters(v);
	}
};
REGISTER_COST_FUNCTION(AngryCostFunction)
*/
