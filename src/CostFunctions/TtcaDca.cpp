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
	
	Vector2D Velocity = agent->getVelocity();
	Vector2D Vnorm = Velocity.getnormalized();

	//get the neighbourhood
	std::vector<PhantomAgent>& agts = world->getNeighboursOfAgent(agent->getID(), range_);

	int NumAgentsVisible = 0;
	// for each agent of the neighbourhood
	for (size_t i = 0; i < agts.size(); i++)
	{
		PhantomAgent &other = agts[i];
		// Compute relative velocity and relative position
		Vector2D relPos = other.position - agent->getPosition();
		Vector2D relVelocity = other.position - agent->getVelocity();

		// Only see agents in front of the direction of motion
		if (relPos.dot(agent->getVelocity()) < 0)
			continue;

		// there is adaptation only if relative velocity is not zero
		if (relVelocity.sqrMagnitude() > eps)
		{
			// computing ttc and dca
			float ttca = -relPos.dot(relVelocity) / relVelocity.sqrMagnitude();
			Vector2D vdca = (relPos + ttca * relVelocity);
			float dca = vdca.magnitude();
			if (ttca < 0) continue;

			// saving the total cost
			float cost = neighborCost(ttca, dca) / relPos.sqrMagnitude(); //simulate num of pixels of an agent in screen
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
	Vector2D TotalGradient;

	float GradTh = 0;
	float GradS = 0;
    
    //get the neighbourhood
    std::vector<PhantomAgent>& agts = world->getNeighboursOfAgent(agent->getID(), range_);

	int NumAgentsVisible = 0;
    // for each agent of the neighbourhood
    for (size_t i = 0; i < agts.size(); i++)
    {
		PhantomAgent &other = agts[i];
        // Compute relative velocity and relative position
        Vector2D relPos = other.position - agent->getPosition();
        Vector2D relVelocity = other.position - agent->getVelocity();

		// Only see agents in front of the direction of motion
		if (relPos.dot(agent->getVelocity()) < 0)
			continue;

        float ttca = 0;
        float dca = 0;
		Vector2D vdca = Vector2D(0, 0);

        // there is adaptation only if relative velocity is not zero
        if (relVelocity.sqrMagnitude() > eps)
        {
            // computing ttc and dca
            ttca = -relPos.dot(relVelocity) / relVelocity.sqrMagnitude();
			vdca = (relPos + ttca * relVelocity);
            dca = vdca.magnitude();
			if (ttca < 0) continue;

            // saving the total cost
            float cost = neighborCost(ttca,dca);
            
            // computing gradients of the cost regarding the speed and velocity of the main agent
            Vector2D velRot = Vector2D(agent->getVelocity().y(),-agent->getVelocity().x());
            float gradTtcaAngle = -(relPos + 2*ttca*relVelocity).dot(velRot) / (relVelocity.dot(relVelocity));
            float gradTtcaSpeed = (relPos + 2*ttca*relVelocity).dot(agent->getVelocity().getnormalized()) / (relVelocity.dot(relVelocity));

            float gradDcaAngle, gradDcaSpeed;
            //if( dca > eps || -dca > eps )
			if(abs(dca) > eps)
			{
                gradDcaAngle = (vdca).dot(gradTtcaAngle*relVelocity + ttca*velRot) / dca;
                gradDcaSpeed = (vdca).dot(gradTtcaSpeed*relVelocity - ttca * (agent->getVelocity().getnormalized()))/ dca;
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
	GradS = 0; //Not working 
	GradTh = clamp(GradTh, -1.f, 1.f);

	// translate the gradient back to Euclidean space
	Vector2D Vnorm = agent->getVelocity().getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);
	Vector2D Gradient = -1 * R*(Vector2D(sin(GradTh), 1 - cos(GradTh))*agent->getVelocity().magnitude() + Vector2D(0, GradS));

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

