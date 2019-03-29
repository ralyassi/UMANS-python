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
#include "tinyxml2.h"
#include <core/policy.h>
#include <core/agent.h>
#include <core/worldBase.h>

/*std::vector<double> Policy::getParameters() const
{
    return parameters_;
}*/

std::vector<std::shared_ptr<CostFunction> > & Policy::getCostFunctions()
{
    return cost_functions_;
}

int Policy::getCostFunctionCount() const
{
    return (int)cost_functions_.size();
}

Vector2D Policy::getNewVelocity(Agent* agent, WorldBase * world) {
    Vector2D NewVel = agent->getVelocity();

    for(unsigned int i = 0; i < cost_functions_.size(); i++)
    {
        NewVel += -1*cost_functions_[i]->GetCostFunctionGradient(agent, world).Gradient;
    }

	return NewVel.getnormalized()*clamp(NewVel.magnitude(), 0.f, agent->getMaximumSpeed());
}

void Policy::addCostFunction(const std::shared_ptr<CostFunction>& costFunction, tinyxml2::XMLElement* args) {
	costFunction->parseParameters(args);
	cost_functions_.push_back(costFunction);
}
