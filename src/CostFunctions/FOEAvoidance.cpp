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

#include <CostFunctions/FOEAvoidance.h>
#include "core/costFunctionFactory.h"
#include <core/agent.h>
#include <core/worldBase.h>
#include <tools/Matrix.h>

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
using namespace std;

constexpr auto SMALL_NUMBER = 0.01;
constexpr auto MIN_DISTANCE = 0.1;
constexpr auto MIN_VELOCITY = 0.01;

float sgn(float val) {
	return (float)((0 < val) - (val < 0));
}

float Importance(float ttc) {
	if (ttc < 0.f || ttc > 10.f) {
		return 0.f;
	}
	float t0 = 5, I0 = 10, a = -I0 / t0;
	float I = a * ttc + I0;
	return clamp(I, 0.1f, 10.f);
	//return 1;
}

float FOEAvoidance::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world) {

	const Vector2D& Position = agent->getPosition();
	const Vector2D& Velocity = agent->getVelocity();
	const Vector2D& Vnorm = Velocity.getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);
	const Matrix& RT = R.transpose();

	if (Velocity.magnitude() == 0)
		return 0;

	float Cost = 0;
	const vector<PhantomAgent>& Neighbors = world->getNeighboursOfAgent(agent->getID(), range_);
	for (const PhantomAgent& neighbor : Neighbors)
	{
		Vector2D Vel = RT * (neighbor.velocity - Velocity);
		Vector2D Pos = RT * (neighbor.position - Position);

		if (Pos.y() < MIN_DISTANCE || Vel.y() > -MIN_VELOCITY)
			continue;

		float xf = Vel.x() / Vel.y();
		float xg = Pos.x() / Pos.y();
		float dx = xg - xf;
		float ttc = -Pos.y() / Vel.y();

		float sigma = (float)(((agent->getRadius() + neighbor.realAgent->getRadius()) / Pos.y()) / log(10));

		float localCost = Importance(ttc)*exp(-abs(dx) / sigma);

		Cost += localCost;
	}

	return Cost;
}

Vector2D FOEAvoidance::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world) {

	const Vector2D& Velocity = agent->getVelocity();
	const Vector2D& Vnorm = Velocity.getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);
	const Matrix& RT = R.transpose();
	Vector2D T(agent->getPosition());

	if (Velocity.magnitude() == 0)
		return 0;

	float gradtheta = 0, gradv = 0;
	const vector<PhantomAgent>& Neighbors = world->getNeighboursOfAgent(agent->getID(), range_);
	for (const PhantomAgent& neighbor : Neighbors)
	{
		Vector2D Vel = RT * (neighbor.velocity - Velocity);
		Vector2D Pos = RT * (neighbor.position - T);

		if (Pos.y() < MIN_DISTANCE || Vel.y() > -MIN_VELOCITY)
			continue;

		float xf = Vel.x() / Vel.y();
		float xg = Pos.x() / Pos.y();
		float dx = xg - xf;
		float ttc = -Pos.y() / Vel.y();

		float sigma = (float)(((agent->getRadius() + neighbor.realAgent->getRadius()) / Pos.y()) / log(10));

		float localgradtheta = Importance(ttc)*exp(-abs(dx) / sigma) * sgn(dx)*(xf*xf - xg * xg - (Velocity.magnitude() / (-Vel.y()))) / sigma;
		float localgradv = Importance(ttc)*exp(-abs(dx) / sigma) * sgn(dx)*(-xf / (-Vel.y())) / sigma;

		gradtheta += localgradtheta;
		gradv += localgradv;
	}

	gradtheta = coefficient_ * clamp(gradtheta, -0.1f, 0.1f);
	//gradtheta = -gradtheta;
	//gradv = clamp(gradv, -1.f, 1.f);
	gradv = 0;

	return -1 * R*((Velocity.magnitude())*Vector2D(sin(gradtheta), 1 - cos(gradtheta)) + Vector2D(0, gradv));

	//cout << "Dv: " << gradv << " Dth: " << gradtheta << endl;
}

void FOEAvoidance::parseParameters(const CostFunctionParameters & params)
{
	range_ = 30;
	CostFunction::parseParameters(params);
}
