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

#include <CostFunctions/GenericCost.h>
#include <core/agent.h>
#include <core/worldBase.h>
#include "core/costFunctionFactory.h"

#include <algorithm>
#include <iostream>
using namespace std;

const std::string GenericCost::Name = "Generic";

GenericCost::GenericCost() {
    name_ = "Generic";
}

GenericCost::~GenericCost() {

}

CostFunctionValues GenericCost::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;
	
	//Here fields of Result should be filled.
	//Result.TotalCost contains the total cost of the function.
	//Result.Gradient contains the gradient that will drive the agent.
	
	return Result;
}

void GenericCost::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
}

REGISTER_COST_FUNCTION(GenericCost)