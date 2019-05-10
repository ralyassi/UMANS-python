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
#include "tools/xmlparser.h"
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

void Policy::addCostFunction(const std::shared_ptr<CostFunction>& costFunction, const CostFunctionParameters &params) {
	costFunction->parseParameters(params);
	cost_functions_.push_back(costFunction);
}
