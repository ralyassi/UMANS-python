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
#include <core/world.h>
#include <core/agent.h>
#include <math.h>
#include <limits>
#include <iostream>
#include "tools/Matrix.h"
using namespace std;

const std::string TtcaDca::Name = "TtcaDca";
const float eps = 0.00000001;

/*
 * Initialise parameters with default values
 */
TtcaDca::TtcaDca() {
    sigTtca_ = 1.0;
    sigDca_ = 3.5;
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
    return exp(-0.5*( (ttca/sigTtca_)*(ttca/sigTtca_) + (dca/sigDca_)*(dca/sigDca_) ) );
}

CostFunctionValues TtcaDca::GetCostFunctionGradient(Agent* agent, World * world) {

	CostFunctionValues Result;
	
	Vector2D Velocity = agent->getVelocity();
	Vector2D Vnorm = Velocity.getnormalized();
	Matrix R(Vector2D(Vnorm.y(), -Vnorm.x()), Vnorm);

    Result.TotalCost = 0;
    
    //get the neighbourhood
    std::vector<Agent* > agts = world->getNeighboursOfAgent(agent->getID(), 50);

    // for each agent of the neighbourhood
    for (int i = 0; i < agts.size(); i++)
    {
        // Compute relative velocity and relative position
        Vector2D relPos = agent->getPosition() - agts[i]->getPosition() ;
        Vector2D relVelocity = agent->getVelocity() - agts[i]->getVelocity() ;

        float ttca = 0;
        float dca = 0;
        Vector2D Grad = new Vector2D(0,0);

        // there is adaptation only if relative velocity is not zero
        if (relVelocity.sqrMagnitude() > eps)
        {
            // computing ttc and dca
            ttca = -relPos.dot(relVelocity) / relVelocity.sqrMagnitude();
            dca = (relPos + ttca * relVelocity).magnitude();
			if (ttca < 0) continue;

            // saving the total cost
            float cost = Cost(ttca,dca);
            Result.TotalCost += cost / agts.size();
            
            // computing gradients of the cost regarding the speed and velocity of the main agent
            Vector2D velRot = new Vector2D(agent->getVelocity().y(),-agent->getVelocity().x());
            float gradTtcaAngle = -(relPos + 2*ttca*relVelocity).dot(velRot) / (relVelocity.dot(relVelocity));
            float gradTtcaSpeed = (relPos + 2*ttca*relVelocity).dot(agent->getVelocity().getnormalized()) / (relVelocity.dot(relVelocity));

            float gradDcaAngle, gradDcaSpeed;
            if( dca > eps || -dca > eps ) { 
                gradDcaAngle = (relPos + ttca * relVelocity).dot(gradTtcaAngle*relVelocity + ttca*velRot) / dca;
                gradDcaSpeed = (relPos + ttca * relVelocity).dot(gradTtcaSpeed*relVelocity - ttca * (agent->getVelocity().getnormalized()))/ dca;
            }
            else { 
                //TODO non fixed gradient
                gradDcaAngle = 0;//std::numeric_limits<float>::max();
                gradDcaSpeed = 0;//std::numeric_limits<float>::max();
            }

            float newSpeed = cost * ( gradTtcaSpeed * (ttca/(sigTtca_*sigTtca_)))
                +cost * ( gradDcaSpeed * (dca/(sigDca_*sigDca_)));
            float newAngle = cost * ( gradTtcaAngle * (ttca/(sigTtca_*sigTtca_)))
                +cost * ( gradTtcaAngle * (dca/(sigDca_*sigDca_)));

            newSpeed *= coefficient_;
            newAngle *= coefficient_;

            Grad = -1*R*Vector2D(sin(newAngle), 1 - cos(newAngle))*agent->getVelocity().magnitude();
            Grad = Grad + newSpeed * agent->getVelocity().getnormalized();

            //Grad = -1*R*Vector2D(sin(newAngle), 1 - cos(newAngle))*newSpeed;
        }
        //Result.Gradient -= Grad / agts.size();
        Result.Gradient -= Grad;
    }
	return Result;
}
