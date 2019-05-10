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

#include <CostFunctions/RandomFunction.h>
#include <core/agent.h>
#include "core/costFunctionFactory.h"

#include <iostream>
using namespace std;

const std::string RandomFunction::Name = "RandomFunction";

RandomFunction::RandomFunction() {
    name_ = "RandomFunction";
	RNGengine.seed(RNGSeed);
	//Range of the distribution [-1,1]
	RNGdistribution = uniform_real_distribution<float>(-1.f, 1.f);
}

RandomFunction::~RandomFunction() {

}
CostFunctionValues RandomFunction::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	CostFunctionValues Result;

	Result.Gradient = coefficient_*Vector2D(RNGdistribution(RNGengine), RNGdistribution(RNGengine));	
	
	return Result;
}

void RandomFunction::parseParameters(const CostFunctionParameters & params)
{
	CostFunction::parseParameters(params);
}

REGISTER_COST_FUNCTION(RandomFunction)
