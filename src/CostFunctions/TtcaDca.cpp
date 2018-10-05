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

#include <iostream>
using namespace std;

TtcaDcaAvoidance::TtcaDcaAvoidance() {
    sigTtca_ = 10;
    sigDca_ = 1.0;
}

TtcaDcaAvoidance::~TtcaDcaAvoidance() {

}

CostFunctionValues TtcaDcaAvoidance::GetCostFunctionGradient(Agent* agent, World * world) {

	CostFunctionValues Result;

    Result.TotalCost = 0;
    
    std::vector<Agent* > agts = world->getNeighboursOfAgent(agent->getID(), 50);

    for (int i = 0; i < agts.size(); i++)
    {
        //Vector2D relPos = agts[i]->getPosition() - agent->getPosition();
        Vector2D relPos = agent->getPosition() - agts[i]->getPosition() ;
        //Vector2D relVelocity = agts[i]->getVelocity() - agent->getVelocity();
        Vector2D relVelocity = agent->getVelocity() - agts[i]->getVelocity() ;

        float ttca = 0;
        float dca = 0;
        float Cost = 0;
        Vector2D Grad = new Vector2D(0,0);

        if (relVelocity.sqrMagnitude() > 0)
        {
            ttca = - relPos.dot(relVelocity) / relVelocity.sqrMagnitude();

            dca = (relPos + ttca * relVelocity).magnitude();

            float Cost = exp(-0.5*( (ttca/sigTtca_)*(ttca/sigTtca_) + (dca/sigDca_)*(dca/sigDca_) ) );

            Result.TotalCost += Cost / agts.size();

            Vector2D tempo = new Vector2D(agent->getVelocity().y(),-agent->getVelocity().x());

            Vector2D * ptr;
            
            ptr = &tempo;

            float gradTtcaAngle = -(relPos + 2*ttca*relVelocity).dot(ptr) / (relVelocity.dot(relVelocity));

            *ptr = agent->getVelocity().getnormalized();

            float gradTtcaSpeed = (relPos + 2*ttca*relVelocity).dot(ptr) / (relVelocity.dot(relVelocity));

            Vector2D velRot = new Vector2D(agent->getVelocity().y(),-agent->getVelocity().x());
            *ptr = (gradTtcaAngle*relVelocity + ttca*velRot);

            float gradDcaAngle = (relPos + ttca * relVelocity).dot(ptr) / dca;

            *ptr = gradTtcaSpeed*relVelocity - ttca * (agent->getVelocity().getnormalized());

            float gradDcaSpeed = (relPos + ttca * relVelocity).dot(ptr)/ dca;

            if( dca > 0 )
            {
                gradDcaSpeed = (relPos + ttca * relVelocity).dot(ptr)/ dca;
            }
            else
            {
                gradDcaSpeed = 2147483647;
            }

            float newSpeed = -Cost * ( gradTtcaSpeed * (ttca/(sigTtca_*sigTtca_)))
                            -Cost * ( gradDcaSpeed * (dca/(sigDca_*sigDca_)));
            float newAngle = -Cost * ( gradTtcaAngle * (ttca/(sigTtca_*sigTtca_)))
                                -Cost * ( gradTtcaAngle * (dca/(sigDca_*sigDca_)));

            Grad = new Vector2D(cos(newAngle),sin(newAngle));
            Grad = Grad * newSpeed;
        }

        Result.Gradient = Grad / agts.size();
    }

	return Result;
}
