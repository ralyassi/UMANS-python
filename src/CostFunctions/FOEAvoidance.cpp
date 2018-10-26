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

#include <CostFunctions/FOEAvoidance.h>
#include <core/agent.h>
#include <core/world.h>
#include <tools/Matrix.h>

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>
using namespace std;


const std::string FOEAvoidance::Name = "FOEAvoidance";

constexpr auto SMALL_NUMBER = 0.01;

FOEAvoidance::FOEAvoidance() {
    name_ = "FOEAvoidance";
}

FOEAvoidance::~FOEAvoidance() {

}

float sgn(float val) {
	return (0 < val) - (val < 0);
}

CostFunctionValues FOEAvoidance::GetCostFunctionGradient(Agent* agent, World * world) {
	CostFunctionValues Result;
	
	Vector2D Velocity = agent->getVelocity();
	Vector2D Vnorm = Velocity.getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);
	Matrix RT = R.transpose();
	Vector2D T(agent->getPosition());

	float Cost = 0;
	float gradtheta = 0;
	float gradv = 0;
	vector<Agent*> Neighborhs = world->getNeighboursOfAgent(agent->getID(), 25);
	if (!(Velocity.magnitude() > 0)) {
		return Result;
	}
	for (Agent * neighborh : Neighborhs) {
		Vector2D Vel = RT*(neighborh->getVelocity() - Velocity);
		Vector2D Pos = RT*(neighborh->getPosition() - T);

		if (Pos.y() < SMALL_NUMBER || Vel.y() > SMALL_NUMBER) {
			continue;
		}

		float xf = Vel.x() / Vel.y();
		float xg = Pos.x() / Pos.y();
		float dx = xg - xf;

		float sigma = ((agent->getRadius() + neighborh->getRadius()) / Pos.y()) / log(10);

		float localCost = exp(-abs(dx) / sigma);
		float localgradtheta = exp(-abs(dx) / sigma) * sgn(dx)*(xf*xf - xg * xg - (Velocity.magnitude()/(-Vel.y())))/sigma;
		float localgradv = exp(-abs(dx) / sigma) * sgn(dx)*(-xf / (-Vel.y())) / sigma;
		
		gradtheta += localgradtheta;
		gradv += localgradv;
		Cost += localCost;
	}
	
	//gradv = 0;
	//gradtheta = -gradtheta;
	Result.TotalCost = Cost;
	Result.Gradient = -1*R*((Velocity.magnitude())*Vector2D(sin(gradtheta), 1-cos(gradtheta)) + Vector2D(0,gradv));

	//cout << "Dv: " << gradv << " Dth: " << gradtheta << endl;

	return Result;
}
