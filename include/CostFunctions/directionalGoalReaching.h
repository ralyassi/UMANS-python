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

#ifndef LIB_DIRGOAL_REACHING_H
#define LIB_DIRGOAL_REACHING_H

#include <core/costFunction.h>

/*
 * Performs a directional goal reaching at the desired speed of the agent.
 * CF = AV - ADS*GD
 * CF: Cost function, ADS: Agent Desired Speed, AV: Agent current Velocity.
 */
class DirGoalReaching : public CostFunction
{
 private:
  
 public:
	 const static std::string Name;
	 const static std::string GetName() { return "DirectionalGoalReaching"; }

	DirGoalReaching();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world);
  void parseParameters(const CostFunctionParameters & params) override;

  virtual ~DirGoalReaching();
};

#endif //LIB_DIRGOAL_REACHING_H
