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


const std::string PowerLaw::Name = "PowerLaw";

PowerLaw::PowerLaw() {
    name_ = "PowerLaw";
}

PowerLaw::~PowerLaw() {

}


CostFunctionValues PowerLaw::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;
	
	Vector2D AgentPosition = agent->getPosition();
	Vector2D AgentVelocity = agent->getVelocity();
	float AgentRadius = agent->getRadius();

	vector<PhantomAgent> neighbors = world->getNeighboursOfAgent(agent->getID(), 10000);
	for (PhantomAgent& other : neighbors) {
		if (other.realAgent == agent) {
			continue;
		}
		Vector2D x = AgentPosition - other.position;
		Vector2D v = AgentVelocity - other.position;

		float R = other.realAgent->getRadius() + AgentRadius;
		float a = v.dot(v), b = -x.dot(v), c = x.dot(x) - R*R;
		float d = b * b - a * c;
		if (d <= 0) {
			continue;
		}
		float tau = (b - sqrt(d)) / a;
		if ((tau) < 0.001) {
			continue;
		}

		float E = exp(-tau / tau0) / (tau*tau);

		Result.Gradient += E / a * (2 / tau + 1 / tau0)*(v - (a*x + b * v) / sqrt(d));
		Result.TotalCost += E;
	}

	Result.Gradient = coefficient_ * Result.Gradient;
	Result.TotalCost = coefficient_ * Result.TotalCost;
	return Result;
}

void PowerLaw::parseParameters(tinyxml2::XMLElement * v)
{
	CostFunction::parseParameters(v);
	float val;
	if (v->QueryFloatAttribute("tau0", &val) == tinyxml2::XML_SUCCESS) {
		tau0 = val;
	}
}

REGISTER_COST_FUNCTION(PowerLaw)