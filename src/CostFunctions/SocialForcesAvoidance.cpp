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

	// B = semi-minor axis of an ellipse, describing the repulsive potential,
	// defined in Eq. 4 of the paper as: B(R) = 0.5 * sqrt[(||R|| + ||R - Vb*dt*eb||)^2 - (Vb*dt)^2],
	// so D_Bsq2(R) = (||R|| + ||R - Vb*dt*eb||)^2 - (Vb*dt)^2
	const Vector2D& R2 = (R - Vb * dt*eb);
	float magR2 = R2.magnitude();
	float Bsquared2 = pow(magR + magR2, 2) - pow(Vb*dt, 2);
	if (Bsquared2 <= 0)
		return Vector2D(0, 0);

	float B = 0.5f*sqrtf(Bsquared2);
	if (B < 0.001f)
		return Vector2D(0, 0);

	// Let's simplify "R - Vb*dt*eb" to "X(R)". (This is "R2" in the code above.)

	// Potential(R) = V0 * e^(-B(R) / sigma)
	// Gradient(R) = R * V0 * e^(-B(R) / sigma) * -D(B(R)) / sigma,
	// where D(B(R)) = derivative of "B(R) = 0.5 * sqrt[(||R|| + ||X(R)||)^2 - (Vb*dt)^2] = 0.5 * sqrt(BSquared2)"
	//               = 1/(4*sqrt(BSquared2)) * D(Bsq2(R))
	//               = 1/(4*2B) * D(Bsq2(R))   { because sqrt(Bsq2) = 2B }
	//               = 1/(8B) * D(Bsq2(R))

	// and D(Bsq2(R)) = 2 * (||R|| + ||X(R)||) * [ D(R) + D(X(R)) ]
	//                = 2 * (||R|| + ||X(R)||) * [  1   + 2||R|| - 2||X||*cos(angle(R,X)) ]
	const float D_Bsq2 = 2 * (magR + magR2) * (1 + 2 * magR - 2 * magR2*cosAngle(R, R2));

	//const Vector2D& DB = (1 / (8 * B)) *(pow(magR + magR2, 2) / (magR * magR2))*R;
	const float D_B = (1 / (8 * B)) * D_Bsq2;

	// finally, Force = -Gradient(R), so the two minuses cancel out
	const Vector2D& Force = R * V0 * exp(-B / sigma) * D_B / sigma;

	// scale the force down if the other agent is outside our view
	const float viewingAngleHalf = (float)(100.0 * PI / 180.0);
	const float ScaleOutsideView = 0.5f;
	float Scale = (angle(agent->getVelocity(), -R) < viewingAngleHalf ? 1 : ScaleOutsideView);
	return Scale * Force;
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

	// Potential = U0 * e^(-dist / R)
	// Derivative = U0 * e^(-dist / R) * -1/R, because dist can be treated as a constant here
	// (unlike B in the agent-interaction force, which depends on the difference between agent positions)
	float derivateOfPotential = -U0 * exp(-dist / R) / R;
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
