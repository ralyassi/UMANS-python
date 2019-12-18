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

#include <CostFunctions/TtcaDca.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include <math.h>
#include <limits>
#include <iostream>
#include "tools/Matrix.h"
#include "core/costFunctionFactory.h"

using namespace std;

const double eps = 0.0000001;

/*
 * The cost function for a single ttca-dca pair
 */
float TtcaDca::costForTtcaDca(float ttca, float dca) const
{
    return (float)exp(-0.5*( pow(ttca/sigTtca_,2) + pow(dca/sigDca_,2) ) );
}

float TtcaDca::getMovementCost(const Vector2D& velocity, const Agent* agent) const
{
	float alpha = angle(velocity, agent->ComputePreferredVelocity());
	float ds = (velocity.magnitude() - agent->getPreferredSpeed()); 
	
	float C_angle = (float)exp(-0.5 * pow(alpha / sigAngle_goal_, 2.0));
	float C_speed = (float)exp(-0.5 * pow(ds / sigSpeed_goal_, 2.0));

	return 1 - (C_angle + C_speed) / 2.0f;
}

std::pair<float, float> TtcaDca::getMovementCostGradient(const Vector2D& velocity, const Agent* agent) const
{
	float alpha = counterClockwiseAngle(velocity, agent->ComputePreferredVelocity());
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

	// --- movement towards the goal

	float MovementCost = getMovementCost(velocity, agent);

	// --- collision avoidance

	float ObstacleCost = 0; 
	float ObstacleCostScale = 0;

	// for each agent of the neighbourhood
	const auto& neighbors = agent->getNeighborSubsetInRange(range_);
	for (const auto& neighbor : neighbors)
	{
		// Compute relative velocity and relative position
		const Vector2D& relPos = neighbor.position - Position;
		const Vector2D& relVelocity = neighbor.velocity - velocity;

		// Only see agents in front of the direction of motion
		if (relPos.dot(velocity) < 0)
			continue;

		// there is adaptation only if relative velocity is not zero
		if (relVelocity.sqrMagnitude() > eps)
		{
			// computing ttc and dca
			const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
				Radius, Position, velocity, 
				neighbor.realAgent->getRadius(), neighbor.position, neighbor.velocity);

			if (ttca_dca.first < 0) continue;

			// computing the cost for this neighbor
			float scale = 1 / relPos.sqrMagnitude(); //simulate num of pixels of an agent in screen
			ObstacleCostScale += scale;

			float cost = costForTtcaDca(ttca_dca.first, ttca_dca.second) * scale;
			ObstacleCost += cost;
		}
	}
	
	if (ObstacleCostScale > 0)
		ObstacleCost /= ObstacleCostScale;

	// --- total
	
	return ObstacleCost + MovementCost;
}

Vector2D rotateGradientToEuclideanCoordinates(const float GradTh, const float GradS, const Vector2D& direction, const float speed)
{
	Matrix R(Vector2D(direction.y(), -direction.x()), direction);
	return R * (Vector2D(sin(GradTh), 1 - cos(GradTh))*speed + Vector2D(0, GradS));
}

Vector2D TtcaDca::GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const
{
	const float Radius = agent->getRadius();
	const Vector2D& Position = agent->getPosition();
	const Vector2D& VelNorm = velocity.getnormalized();
	const float VelMagnitude = velocity.magnitude();
	const Vector2D VelRot(velocity.y(), -velocity.x());

	// --- collision avoidance
    
	float GradTh = 0;
	float GradS = 0;
	float totalScale = 0;

    // for each agent of the neighbourhood
	const auto& neighbors = agent->getNeighborSubsetInRange(range_);
	for (const auto& neighbor : neighbors)
    {
		// Compute relative velocity and relative position
		const Vector2D& relPos = neighbor.position - Position;
		const Vector2D& relVelocity = neighbor.velocity - velocity;

		// Only see agents in front of the direction of motion
		if (relPos.dot(velocity) < 0)
			continue;

        // there is adaptation only if relative velocity is not zero
		float relVelocitySqrMagnitude = relVelocity.sqrMagnitude();
        if (relVelocitySqrMagnitude > eps)
        {
			/*// Option 1: TTCA and DCA according to our reusable functions
			const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
				Radius, Position, velocity,
				neighbor.realAgent->getRadius(), neighbor.position, neighbor.velocity);
			float ttca = ttca_dca.first;
			float dca = ttca_dca.second;*/

			// Option 2: TTCA and DCA according to Dutra et al.
			float ttca = -relPos.dot(relVelocity) / relVelocitySqrMagnitude;
			const Vector2D& vdca = (relPos + ttca * relVelocity);
			float dca = vdca.magnitude();

			if (ttca < 0.001) 
				continue;

			// skip extreme TTCAs
			if (ttca > 10)
				continue;

            // compute the cost based on TTCA and DCA
            float cost = costForTtcaDca(ttca, dca);
            
            // Partial derivatives of TTCA and DCA (Eq. 36 and 37 of Dutra et al.)
			const Vector2D& rel = (relPos + 2 * ttca*relVelocity);
            float gradTtcaAngle = -rel.dot(VelRot) / relVelocitySqrMagnitude;
			float gradTtcaSpeed = rel.dot(VelNorm) / relVelocitySqrMagnitude;

            float gradDcaAngle, gradDcaSpeed;
			if (abs(dca) > eps)
			{
                gradDcaAngle = vdca.dot(gradTtcaAngle*relVelocity + ttca * VelRot) / dca;
                gradDcaSpeed = vdca.dot(gradTtcaSpeed*relVelocity - ttca * VelNorm) / dca;
            }
            else 
			{ 
                //TODO non fixed gradient
                gradDcaAngle = 0;//std::numeric_limits<float>::max();
                gradDcaSpeed = 0;//std::numeric_limits<float>::max();
            }

			// Gradients of the obstacle cost function (Eq. 16 and 17 in Dutra et al.)
			float ttcaFrac = ttca / (sigTtca_*sigTtca_);
			float dcaFrac = dca / (sigDca_*sigDca_);
            float gradCSpeed = -cost * gradTtcaSpeed * ttcaFrac + gradDcaSpeed * dcaFrac;
            float gradCAngle = -cost * gradTtcaAngle * ttcaFrac + gradDcaAngle * dcaFrac;

			// The original method does this per pixel; we do it per obstacle.
			// To simulate the "number of pixels" for this obstacle, scale by the distance
			float scale = 1 / relPos.sqrMagnitude();
			totalScale += scale;

			GradTh += gradCAngle * scale;
			GradS += gradCSpeed * scale;
        }
    }

	// The original method averages over all pixels. 
	// To simulate this, we should divide by the total scale we've applied per obstacle.
	if (totalScale > 0)
	{
		GradTh /= totalScale;
		GradS /= totalScale;
	}

	// --- add the "goal reaching" component

	const auto& GradThS_movement = getMovementCostGradient(velocity, agent);
	GradTh = GradThS_movement.first;
	GradS = GradThS_movement.second;

	// clamp the change in angle
	//GradTh = clamp(GradTh, -1.f, 1.f);
	
	Vector2D Gradient;

	if (VelMagnitude < 0.1)
	{
		// If the velocity is exactly zero, then the transformation will return (0,0) and the agent will never start moving.
		Gradient = rotateGradientToEuclideanCoordinates(GradTh, GradS,
			agent->ComputePreferredVelocity().getnormalized(), agent->ComputePreferredVelocity().magnitude());
	}
	else
	{
		Gradient = rotateGradientToEuclideanCoordinates(GradTh, GradS, VelNorm, VelMagnitude);
	}

	return coefficient_ * Gradient;
}

void TtcaDca::parseParameters(const CostFunctionParameters & params)
{
	range_ = 50;
	CostFunction::parseParameters(params);
	params.ReadFloat("sigmaAngle_goal", sigAngle_goal_);
	params.ReadFloat("sigmaSpeed_goal", sigSpeed_goal_);
	params.ReadFloat("sigmaTtca", sigTtca_);
	params.ReadFloat("sigmaDca", sigDca_);
}

