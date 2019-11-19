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
float TtcaDca::neighborCost(float ttca, float dca) const
{
    return (float)exp(-0.5*( (ttca/sigTtca_)*(ttca/sigTtca_) + (dca/sigDca_)*(dca/sigDca_) ) );
}

float TtcaDca::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	float TotalCost = 0; 
	
	const float Radius = agent->getRadius();
	const Vector2D& Position = agent->getPosition();
	const Vector2D& Velocity = agent->getVelocity();

	//get the neighbourhood
	std::vector<PhantomAgent>& agts = world->getNeighboursOfAgent(agent->getID(), range_);

	int NumAgentsVisible = 0;
	// for each agent of the neighbourhood
	for (size_t i = 0; i < agts.size(); i++)
	{
		PhantomAgent &other = agts[i];

		// Compute relative velocity and relative position
		const Vector2D& relPos = other.position - Position;
		const Vector2D& relVelocity = other.velocity - Velocity;

		// Only see agents in front of the direction of motion
		if (relPos.dot(Velocity) < 0)
			continue;

		// there is adaptation only if relative velocity is not zero
		if (relVelocity.sqrMagnitude() > eps)
		{
			// computing ttc and dca
			const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
				Radius, Position, Velocity, 
				other.realAgent->getRadius(), other.position, other.velocity);

			if (ttca_dca.first < 0) continue;

			// computing the cost for this neighbor
			float cost = neighborCost(ttca_dca.first, ttca_dca.second) / relPos.sqrMagnitude(); //simulate num of pixels of an agent in screen
			TotalCost += cost;

			++NumAgentsVisible;
		}
	}
	
	if (NumAgentsVisible > 0)
		TotalCost /= (float)NumAgentsVisible;
	
	return TotalCost;
}

Vector2D TtcaDca::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world)
{
	float GradTh = 0;
	float GradS = 0;

	const float Radius = agent->getRadius();
	const Vector2D& Position = agent->getPosition();
	const Vector2D& Velocity = agent->getVelocity();
	const Vector2D& VelNorm = Velocity.getnormalized();
	const Vector2D VelRot(Velocity.y(), -Velocity.x());
    
    //get the neighbourhood
    std::vector<PhantomAgent>& agts = world->getNeighboursOfAgent(agent->getID(), range_);

	int NumAgentsVisible = 0;
    // for each agent of the neighbourhood
    for (size_t i = 0; i < agts.size(); i++)
    {
		PhantomAgent &other = agts[i];

		// Compute relative velocity and relative position
		const Vector2D& relPos = other.position - Position;
		const Vector2D& relVelocity = other.velocity - Velocity;
		

		// Only see agents in front of the direction of motion
		if (relPos.dot(Velocity) < 0)
			continue;

        // there is adaptation only if relative velocity is not zero
		float relVelocitySqrMagnitude = relVelocity.sqrMagnitude();
        if (relVelocitySqrMagnitude > eps)
        {
			// computing ttc and dca
			const auto& ttca_dca = ComputeTimeAndDistanceToClosestApproach(
				Radius, Position, Velocity,
				other.realAgent->getRadius(), other.position, other.velocity);
			float ttca = ttca_dca.first;
			float dca = ttca_dca.second;

			if (ttca < 0) continue;

			const Vector2D& vdca = (relPos + ttca * relVelocity);

            // compute the cost based on TTCA and DCA
            float cost = neighborCost(ttca, dca);
            
            // computing gradients of the cost regarding the speed and velocity of the main agent
			
            float gradTtcaAngle = -(relPos + 2*ttca*relVelocity).dot(VelRot) / relVelocitySqrMagnitude;
            float gradTtcaSpeed = (relPos + 2*ttca*relVelocity).dot(VelNorm) / relVelocitySqrMagnitude;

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

            float gradCSpeed = -cost * ( gradTtcaSpeed * (ttca/(sigTtca_*sigTtca_)) +  gradDcaSpeed * (dca/(sigDca_*sigDca_)));
            float gradCAngle = -cost * ( gradTtcaAngle * (ttca/(sigTtca_*sigTtca_)) + gradDcaAngle * (dca/(sigDca_*sigDca_)));

			GradTh += gradCAngle;
			GradS += gradCSpeed;

			++NumAgentsVisible;
        }
    }

	//GradTh *= coefficient_;
	//GradS *= coefficient_; 
	GradS = 0; // TODO: Not working?
	GradTh = clamp(GradTh, -1.f, 1.f);

	// transform the gradient back to Euclidean space
	Matrix R(Vector2D(VelNorm.y(), -VelNorm.x()), VelNorm);
	Vector2D Gradient = -1 * R*(Vector2D(sin(GradTh), 1 - cos(GradTh))*Velocity.magnitude() + Vector2D(0, GradS));

	if (NumAgentsVisible > 0)
		Gradient = Gradient / (float)NumAgentsVisible;

	return Gradient;
}

void TtcaDca::parseParameters(const CostFunctionParameters & params)
{
	range_ = 50;
	CostFunction::parseParameters(params);
	params.ReadFloat("sigmaTtca", sigTtca_);
	params.ReadFloat("sigmaDca", sigDca_);
}

