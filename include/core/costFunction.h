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

class CostFunction  {
 protected:
  //unsigned int agentId_;
  //float sigMovementCost_;
  //float lambdaMovementCost_;
  //WorldBase* world_;
    std::string name_;
	float coefficient_;
  
 public:
  CostFunction();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world) = 0;
  void setCoefficient(float v);

  virtual ~CostFunction();
  std::string getName() const;
  void setName(const std::string &name);
};

#endif //LIB_COST_FUNCTION_H
