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

#ifndef LIB_COST_FUNCTION_H
#define LIB_COST_FUNCTION_H
#include "tinyxml2.h"
#include <tools/vector2D.h>
#include <string>
//#include <agent/agent.h>
//#include <world/world.h>

class WorldBase;
class Agent;

struct CostFunctionValues {
	float TotalCost = 0;
	Vector2D Gradient = Vector2D(0,0);
};

/*
*
* To create a new cost function you need to create a new class and derive it (public inheritance) from CostFunction.
The function you need to add is const static std::string GetName(). This function must return the name that identifies the function in configuration files.
Then, the function GetCostFunctionGradient(Agent* agent, WorldBase * world) must be overrided implementing the gradient computation to update the agent’s speed.
If your function depends on parameters you can implement the function parseParameters(tinyxml2::XMLElement*  v) to read them from the configuration file. 
Finally in a cpp file you must add REGISTER_COST_FUNCTION(MyNewFunction) 

Example:
  MyNewFunction.h
  
  class MyNewFunction : public CostFunction{
  public:
	const static std::string GetName() { return "MyNewFunctionId"; }
	CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world) override;
	void parseParameters(tinyxml2::XMLElement*  v) override;
  };
  
  MyNewFunction.cpp

  CostFunctionValues MyNewFunction::GetCostFunctionGradient(Agent* agent, WorldBase * world) {
	//Implementation
 }
 void MyNewFunction::parseParameters(tinyxml2::XMLElement*  v) {
	//Implementation
 }

  REGISTER_COST_FUNCTION(MyNewFunction)
*
*
*
*
*/
class CostFunction  {
 protected:
  //unsigned int agentId_;
  //float sigMovementCost_;
  //float lambdaMovementCost_;
  //WorldBase* world_;
    std::string name_;
	float coefficient_ = 1;
  
 public:
  CostFunction();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world) = 0;
  /**
  * Parses the parameters of the cost function.
  */
  virtual void parseParameters(tinyxml2::XMLElement*  v);

  virtual ~CostFunction();
  std::string getName() const;
  void setName(const std::string &name);
};

#endif //LIB_COST_FUNCTION_H
