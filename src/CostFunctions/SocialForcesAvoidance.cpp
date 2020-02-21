/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <CostFunctions/SocialForcesAvoidance.h>
#include <core/agent.h>
#include <core/worldBase.h>

Vector2D SocialForcesAvoidance::ComputeAgentInteractionForce(const Agent* agent, const PhantomAgent& other) const
{
	const Vector2D& R = agent->getPosition() - other.position;
	float magR = R.magnitude();
	
	// if the agents are already colliding right now, don't apply any force; we'll do this via contact forces instead
	if (magR <= agent->getRadius() + other.realAgent->getRadius())
		return Vector2D(0, 0);

	float Vb = other.velocity.magnitude();
	const Vector2D& eb = other.realAgent->getPreferredVelocity().getnormalized();

	// B = semi-minor axis of an ellipse, describing the repulsive potential
	float magR2 = (R - Vb * dt*eb).magnitude();
	float Bsquared2 = pow(magR + magR2, 2) - pow(Vb*dt, 2);
	if (Bsquared2 <= 0)
		return Vector2D(0, 0);

	float B = 0.5f*sqrtf(Bsquared2);
	if (B < 0.001f)
		return Vector2D(0,0);

	// Potential = V0 * e^(-B / sigma)
	// Derivative = V0 * e^(-B / sigma) * DB / sigma, where DB = the following:
	const Vector2D& DB = (1 / (4 * B))*(pow(magR + magR2, 2) / (magR * magR2))*R;

	return V0 * exp(-B / sigma) * DB;
}

Vector2D SocialForcesAvoidance::ComputeObstacleInteractionForce(const Agent* agent, const LineSegment2D& obstacle) const
{
	// find the nearest point on the obstacle
	const Vector2D& nearest = nearestPointOnLine(agent->getPosition(), obstacle.first, obstacle.second, true);
	const Vector2D& diff = agent->getPosition() - nearest;
	
	// if the distance is extremely small, ignore it
	float dist = diff.magnitude();
	if (dist < 0.001f)
		return Vector2D(0, 0);

	// Potential = U0 * e^(dist / R)
	// Derivative = U0 * e^(dist / R) * 1/R, because dist can be treated as a constant here
	// (unlike B in the agent-interaction force, which depends on the difference between agent positions)
	float derivateOfPotential = U0 * exp(dist / R) / R;
	return -diff.getnormalized() * derivateOfPotential;
}

void SocialForcesAvoidance::parseParameters(const CostFunctionParameters & params)
{
	ForceBasedFunction::parseParameters(params);
	params.ReadFloat("dt", dt);
	params.ReadFloat("V0", V0);
	params.ReadFloat("sigma", sigma);
	params.ReadFloat("U0", V0);
	params.ReadFloat("R", R);
}
