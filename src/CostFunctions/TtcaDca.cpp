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

#include <CostFunctions/TtcaDca.h>
#include <core/worldBase.h>
#include <core/agent.h>
#include <math.h>
#include <limits>
#include <iostream>
#include "tools/Matrix.h"
#include "core/costFunctionFactory.h"
using namespace std;

const std::string TtcaDca::Name = "TtcaDca";
const double eps = 0.0000001;

/*
 * Initialise parameters with default values
 */
TtcaDca::TtcaDca() {

}

bool TtcaDca::setSigTtca(float sigTtca){
    bool success = true;
    if(sigTtca < 0 || sigTtca > 10){ success = false; }
    else{ sigTtca_ = sigTtca; }
    return success;
}

bool TtcaDca::setSigDca(float sigDca){
    bool success = true;
    if(sigDca < 0 || sigDca > 10){ success = false; }
    else{ sigDca_ = sigDca; }
    return success;
}

/*
 * Compute the cost function
 */
float TtcaDca::Cost(float ttca, float dca){
    return (float)exp(-0.5*( (ttca/sigTtca_)*(ttca/sigTtca_) + (dca/sigDca_)*(dca/sigDca_) ) );
}

CostFunctionValues TtcaDca::GetCostFunctionGradient(Agent* agent, WorldBase * world) {

	CostFunctionValues Result;
	
	Vector2D Velocity = agent->getVelocity();
	Vector2D Vnorm = Velocity.getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);

    Result.TotalCost = 0;
	float GradTh = 0;
	float GradS = 0;
    
    //get the neighbourhood
    std::vector<PhantomAgent> agts = world->getNeighboursOfAgent(agent->getID(), 50);
	//std::vector<Agent* > agts = world->getNeighboursOfAgent(agent->getID(), agent->getRadius()*20);

	int NumAgentsVisible = 0;
    // for each agent of the neighbourhood
    for (size_t i = 0; i < agts.size(); i++)
    {
		PhantomAgent &other = agts[i];
        // Compute relative velocity and relative position
        Vector2D relPos = other.position - agent->getPosition();
        Vector2D relVelocity = other.position - agent->getVelocity();

		//Only see agents in front of the direction of motion
		if (relPos.dot(agent->getVelocity()) < 0) {
			continue;
		}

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
            float cost = Cost(ttca,dca);
			cost = cost * (coefficient_ / relPos.sqrMagnitude()); //simulate num of pixels of an agent in screen
            Result.TotalCost += cost;
            
            // computing gradients of the cost regarding the speed and velocity of the main agent
            Vector2D velRot = Vector2D(agent->getVelocity().y(),-agent->getVelocity().x());
            float gradTtcaAngle = -(relPos + 2*ttca*relVelocity).dot(velRot) / (relVelocity.dot(relVelocity));
            float gradTtcaSpeed = (relPos + 2*ttca*relVelocity).dot(agent->getVelocity().getnormalized()) / (relVelocity.dot(relVelocity));

            float gradDcaAngle, gradDcaSpeed;
            //if( dca > eps || -dca > eps ) { 
			if(abs(dca) > eps){
                gradDcaAngle = (vdca).dot(gradTtcaAngle*relVelocity + ttca*velRot) / dca;
                gradDcaSpeed = (vdca).dot(gradTtcaSpeed*relVelocity - ttca * (agent->getVelocity().getnormalized()))/ dca;
            }
            else { 
                //TODO non fixed gradient
                gradDcaAngle = 0;//std::numeric_limits<float>::max();
                gradDcaSpeed = 0;//std::numeric_limits<float>::max();
            }

            float gradCSpeed = -cost * ( gradTtcaSpeed * (ttca/(sigTtca_*sigTtca_)) +  gradDcaSpeed * (dca/(sigDca_*sigDca_)));
            float gradCAngle = -cost * ( gradTtcaAngle * (ttca/(sigTtca_*sigTtca_)) + gradDcaAngle * (dca/(sigDca_*sigDca_)));

            //gradCSpeed *= coefficient_;
            //gradCAngle *= coefficient_;

			GradTh += gradCAngle;
			GradS += gradCSpeed;

			++NumAgentsVisible;
        }
    }
	//GradTh *= coefficient_;
	//GradS *= coefficient_; 
	GradS = 0; //Not working 
	GradTh = clamp(GradTh, -1.f, 1.f);
	
	Result.Gradient = -1 * R*(Vector2D(sin(GradTh), 1 - cos(GradTh))*agent->getVelocity().magnitude() + Vector2D(0, GradS));
	if (NumAgentsVisible > 0) {
		Result.Gradient = Result.Gradient / (float)NumAgentsVisible;
		Result.TotalCost = Result.TotalCost / (float)NumAgentsVisible;
	}
	return Result;
}

void TtcaDca::parseParameters(tinyxml2::XMLElement * v)
{
	CostFunction::parseParameters(v);
	float val;
	if (v->QueryFloatAttribute("sigmaTtca", &val) == tinyxml2::XML_SUCCESS) {
		sigTtca_ = val;
	}
	if (v->QueryFloatAttribute("sigmaDca", &val) == tinyxml2::XML_SUCCESS) {
		sigDca_ = val;
	}
}

REGISTER_COST_FUNCTION(TtcaDca)