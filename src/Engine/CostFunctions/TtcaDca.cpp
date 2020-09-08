/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettr�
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

#include <CostFunctions/TtcaDca.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include <tools/Matrix.h>

using namespace std;

const float eps = 0.001f;

/*
 * The cost function for a single ttca-dca pair
 */
float TtcaDca::costForTtcaDca(float ttca, float dca) const
{
    return (float)exp(-0.5*( pow(ttca/sigTtca_,2) + pow(dca/sigDca_,2) ) );
}

float TtcaDca::getMovementCost(const Vector2D& velocity, const Agent* agent) const
{
	float alpha = angle(velocity, agent->getPreferredVelocity());
	float ds = (velocity.magnitude() - agent->getPreferredSpeed()); 
	
	float C_angle = (float)exp(-0.5 * pow(alpha / sigAngle_goal_, 2.0));
	float C_speed = (float)exp(-0.5 * pow(ds / sigSpeed_goal_, 2.0));

	return 1 - (C_angle + C_speed) / 2.0f;
}

std::pair<float, float> TtcaDca::getMovementCostGradient(const Vector2D& velocity, const Agent* agent) const
{
	float alpha = counterClockwiseAngle(velocity, agent->getPreferredVelocity());
	float ds = (velocity.magnitude() - agent->getPreferredSpeed()); 

	// Gradients of the movement cost C_m (Eq. 14 and 15 in Dutra et al.)
	double DC_angle = -alpha / (2*sigAngle_goal_*sigAngle_goal_) * exp(-0.5 * pow(alpha / sigAngle_goal_, 2.0));
	double DC_speed = ds / (2*sigSpeed_goal_*sigSpeed_goal_) * exp(-0.5 * pow(ds / sigSpeed_goal_, 2.0));

	return { (float)DC_angle, (float)DC_speed };
}

float TtcaDca::GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	const float Radius = agent->getRadius();
	const Vector2D& Position = agent->getPosition();
	const float rangeSquared = range_ * range_;

	// --- movement towards the goal

	float MovementCost = getMovementCost(velocity, agent);

	// --- collision avoidance

	float ObstacleCost = 0; 
	float ObstacleCostScale = 0;

	const auto& neighbors = agent->getNeighbors();

	// for each agent of the neighbourhood
	for (const auto& neighbor : neighbors.first)
	{
		const auto& neighborPos = neighbor.GetPosition();
		if (neighbor.GetDistanceSquared() >= rangeSquared)
			continue;

		// Compute relative velocity and relative position
		const Vector2D& relPos = neighborPos - Position;
		const Vector2D& relVelocity = neighbor.GetVelocity() - velocity;

		// Only see agents in front of the direction of motion
		// --> disabled because it makes the cost function non-smooth
		//if (relPos.dot(velocity) < 0)
		//	continue;

		// there is adaptation only if relative velocity is not zero
		// --> disabled because it makes the cost function non-smooth
		//if (relVelocity.sqrMagnitude() <= eps)
		//	continue;

		// computing ttc and dca
		const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
			Position, velocity, Radius,
			neighborPos, neighbor.GetVelocity(), neighbor.realAgent->getRadius());

		// ignore TTCAs in the past
		// --> disabled because it makes the cost function non-smooth
		//if (ttca_dca.first < 0) 
		//	continue;

		// computing the cost for this neighbor
		float scale = 1 / relPos.sqrMagnitude(); //simulate num of pixels of an agent in screen
		ObstacleCostScale += scale;

		float cost = costForTtcaDca(ttca_dca.first, ttca_dca.second) * scale;
		ObstacleCost += cost;
	}

	// TODO: check neighboring obstacles
	// ...
	
	if (ObstacleCostScale > 0)
		ObstacleCost /= ObstacleCostScale;

	// --- total
	
	return ObstacleCost + MovementCost;
}

Vector2D TtcaDca::GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	// For now, use the approximated gradient

	return CostFunction::GetGradient(velocity, agent, world);

	// Below is the code for the analytical gradient. It seems incorrect, although it literally follows the paper by Dutra et al.

	const float Radius = agent->getRadius();
	const Vector2D& Position = agent->getPosition();
	const float VelMagnitude = velocity.magnitude();
	const Vector2D& VelNorm = velocity / VelMagnitude;
	const Vector2D VelRot(velocity.y, -velocity.x);
	const float rangeSquared = range_ * range_;

	// --- collision avoidance
    
	float GradTh = 0;
	float GradS = 0;
	float totalScale = 0;

    const auto& neighbors = agent->getNeighbors();
	
	// for each agent of the neighbourhood
	for (const auto& neighbor : neighbors.first)
    {
		if (neighbor.GetDistanceSquared() > rangeSquared)
			continue;
		
		// Compute relative velocity and relative position
		const Vector2D& relPos = neighbor.GetPosition() - Position;
		const Vector2D& relVelocity = neighbor.GetVelocity() - velocity;

		// Only see agents in front of the direction of motion
		if (relPos.dot(velocity) < 0)
			continue;

        // there is adaptation only if relative velocity is not zero
		float relVelocitySqrMagnitude = relVelocity.sqrMagnitude();
		if (relVelocitySqrMagnitude <= eps)
			continue;

		/*// Option 1: TTCA and DCA according to our reusable functions
		const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
			Position, velocity, Radius,
			neighbor.position, neighbor.velocity, neighbor.realAgent->getRadius());
		float ttca = ttca_dca.first;
		float dca = ttca_dca.second;
		const Vector2D& vdca = (relPos + ttca * relVelocity);*/

		// Option 2: TTCA and DCA according to Dutra et al.
		// (the only difference is that it does not include agents' radii for DCA)
		float ttca = -relPos.dot(relVelocity) / relVelocitySqrMagnitude;
		const Vector2D& vdca = (relPos + ttca * relVelocity);
		float dca = vdca.magnitude();

		if (ttca <= eps) 
			continue;

		// skip extreme TTCAs
		if (ttca > 10)
			continue;

        // Partial derivatives of TTCA (Eq. 29 and 30 of Dutra et al.)
		const Vector2D& rel = (relPos + 2 * ttca*relVelocity);
        float gradTtcaAngle = -rel.dot(VelRot) / relVelocitySqrMagnitude;
		float gradTtcaSpeed = rel.dot(VelNorm) / relVelocitySqrMagnitude;

		// Partial derivatives of DCA (Eq. 36 and 37 of Dutra et al.)
        float gradDcaAngle, gradDcaSpeed;
		if (abs(dca) > eps)
		{
            gradDcaAngle = vdca.dot(gradTtcaAngle*relVelocity + ttca * VelRot) / dca;
            gradDcaSpeed = vdca.dot(gradTtcaSpeed*relVelocity - ttca * VelNorm) / dca;
        }
        else 
		{ 
            // DCA is too small, so gradient cannot be properly determined
            gradDcaAngle = 0;
            gradDcaSpeed = 0;
        }

		// Overall gradients of the obstacle cost function (Eq. 16 and 17 in Dutra et al.)
		float cost = costForTtcaDca(ttca, dca); 
		float ttcaFrac = ttca / (sigTtca_*sigTtca_);
		float dcaFrac = dca / (sigDca_*sigDca_);
        float gradCSpeed = -cost * (gradTtcaSpeed * ttcaFrac + gradDcaSpeed * dcaFrac);
        float gradCAngle = -cost * (gradTtcaAngle * ttcaFrac + gradDcaAngle * dcaFrac);

		// The original method does this per pixel; we do it per obstacle.
		// To simulate the "number of pixels" for this obstacle, scale by the distance
		float scale = 1 / relPos.sqrMagnitude();
		totalScale += scale;

		GradTh += gradCAngle * scale;
		GradS += gradCSpeed * scale;
    }

	// TODO: check neighboring obstacles
	// ...

	// The original method averages over all pixels. 
	// To simulate this, we should divide by the total scale we've applied per obstacle.
	if (totalScale > 0)
	{
		GradTh /= totalScale;
		GradS /= totalScale;
	}

	// --- add the "goal reaching" component

	const auto& GradThS_movement = getMovementCostGradient(velocity, agent);
	GradTh += GradThS_movement.first;
	GradS += GradThS_movement.second;

	// clamp the change in angle
	//GradTh = clampVector(GradTh, -1.f, 1.f);
	
	Vector2D Gradient;

	if (VelMagnitude < 0.1)
	{
		// If the velocity is zero, then the transformation will return (0,0) and the agent will never start moving.
		Gradient = RotateGradientToEuclideanCoordinates(GradTh, GradS,
			agent->getPreferredVelocity().getnormalized(), agent->getPreferredVelocity().magnitude());
	}
	else
	{
		Gradient = RotateGradientToEuclideanCoordinates(GradTh, GradS, VelNorm, VelMagnitude);
	}

	return Gradient;
}

void TtcaDca::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
	params.ReadFloat("sigmaAngle_goal", sigAngle_goal_);
	params.ReadFloat("sigmaSpeed_goal", sigSpeed_goal_);
	params.ReadFloat("sigmaTtca", sigTtca_);
	params.ReadFloat("sigmaDca", sigDca_);
}

