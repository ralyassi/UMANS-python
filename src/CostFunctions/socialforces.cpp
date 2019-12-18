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

Vector2D SocialForces::ComputeRepulsionForce(const Agent* agent, const PhantomAgent& other) const
{
	const Vector2D& R = agent->getPosition() - other.position;
	float magR = R.magnitude();
	
	// if the agents are already colliding right now, don't apply any force; we'll do this via contact forces instead
	if (magR <= agent->getRadius() + other.realAgent->getRadius())
		return Vector2D(0, 0);

	float Vb = other.velocity.magnitude();
	const Vector2D& eb = other.realAgent->ComputePreferredVelocity().getnormalized();

	// B = semi-minor axis of an ellipse, describing the repulsive potential
	float magR2 = (R - Vb * repulsion_dt*eb).magnitude();
	float Bsquared2 = pow(magR + magR2, 2) - pow(Vb*repulsion_dt, 2);
	if (Bsquared2 <= 0)
		return Vector2D(0, 0);

	float B = 0.5f*sqrtf(Bsquared2);
	if (B < 0.001)
		return Vector2D(0,0);

	// Potential = repulsion_scale * e^(-b / repulsion_sigma)
	// Derivative = repulsion_scale * e^(-b / sigma) * DB, where DB = the following:
	const Vector2D& DB = (1 / (4 * B))*(pow(magR + magR2, 2) / (magR * magR2))*R;

	return repulsion_scale * exp(-B / repulsion_sigma) * DB;
}

void SocialForces::parseParameters(const CostFunctionParameters & params)
{
	ForceBasedFunction::parseParameters(params);
	params.ReadFloat("repulsion_dt", repulsion_dt);
	params.ReadFloat("repulsion_scale", repulsion_scale);
	params.ReadFloat("repulsion_sigma", repulsion_sigma);
}
