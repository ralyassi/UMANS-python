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
#include <core/costFunction.h>
#include <core/worldBase.h>

std::string CostFunction::getName() const
{
    return name_;
}

void CostFunction::setName(const std::string &name)
{
    name_ = name;
}

CostFunction::CostFunction()
//: agentId_(0),
//sigMovementCost_(1.0),
//lambdaMovementCost_(1.0)
{}

CostFunction::~CostFunction() {

}

void CostFunction::parseParameters(tinyxml2::XMLElement*  v) {
	float val;
	if (v->QueryFloatAttribute("coeff", &val) == tinyxml2::XML_SUCCESS) {
		coefficient_ = val;
	}
	  
}

/*
float CostFunction::goalCost() {
  return 0.0;
}

float CostFunction::avoidanceCost() {
  return 0.0;
}

float CostFunction::totalCost() {
  return 0.0;
}
*/
