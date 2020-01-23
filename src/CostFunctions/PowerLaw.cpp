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

#define _EPSILON 0.00001f

Vector2D PowerLaw::ComputeAgentInteractionForce(const Agent* agent, const PhantomAgent& other) const
{
	/*// --- Custom implementation of the method:
	
	// We have a separate function for computing the time to collision.
	// But in this case, we need the individual components hidden inside that function, 
	// so we have to re-do part of the work.

	float tau = ComputeTimeToCollision(
		agent->getRadius(), agent->getPosition(), agent->getVelocity(), 
		other.realAgent->getRadius(), other.position, other.velocity);

	// ignore collisions that are (nearly) immediate
	if (tau < 0.001)
		return Vector2D(0, 0);

	// ignore collisions that are not happening at all
	if (tau == MaxFloat)
		return Vector2D(0, 0);

	// Source: https://journals.aps.org/prl/supplemental/10.1103/PhysRevLett.113.238701/prl_supplemental.pdf
		
	float R = other.realAgent->getRadius() + agent->getRadius();
	const Vector2D& x = other.position - agent->getPosition(); // should be the other way around, but somehow this works better!
	const Vector2D& v = agent->getVelocity() - other.velocity;
	float vDotV = v.dot(v);
	float xDotX = x.dot(x);
	float xDotV = x.dot(v);
	float discr = xDotV * xDotV - vDotV * (xDotX - R * R);
	if (discr <= 0)
		return Vector2D(0, 0);
		
	float component1 = -k * exp(-tau / tau0) * (2 / tau + 1 / tau0) / (vDotV * tau*tau);
	Vector2D component2 = v - (vDotV * x - xDotV * v) / sqrt(discr);

	return component1 * component2;*/

	// --- Port of the original code from Karamouzas et al:

	const Vector2D& pos = agent->getPosition();
	const Vector2D& otherPos = other.position;

	const float distanceSq = (otherPos - pos).sqrMagnitude();
	float radius = other.realAgent->getRadius() + agent->getRadius();
	float radiusSq = radius * radius;

	if (distanceSq == radiusSq)
		return Vector2D(0, 0);

	// if agents are actually colliding use their separation distance 
	if (distanceSq < radiusSq)
	{
		float distance = sqrtf(distanceSq);
		radiusSq = (radius - distance) * (radius - distance);
	}

	const Vector2D w = otherPos - pos; // should be the other way around in theory, but somehow this works!
	const Vector2D v = agent->getVelocity() - other.velocity;
	const float a = v.dot(v);
	const float b = w.dot(v);
	const float c = w.dot(w) - radiusSq;
	float discr = b * b - a * c;
	if (discr > 0 && fabsf(a) > _EPSILON)
	{
		discr = sqrtf(discr);
		const float _m = 2; // the exponent of the power law
		const float t = (b - discr) / a;
		if (t > 0)
			return -k * exp(-t / tau0)*(v - (b*v - a * w) / discr) / (a*powf(t, _m))*(_m / t + 1 / tau0);
	}

	return Vector2D(0, 0);
}

void PowerLaw::parseParameters(const CostFunctionParameters & params)
{
	ForceBasedFunction::parseParameters(params);
	params.ReadFloat("k", k);
	params.ReadFloat("tau0", tau0);
}
