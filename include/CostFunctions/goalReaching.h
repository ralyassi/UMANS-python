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


#ifndef LIB_GOAL_REACHING_H
#define LIB_GOAL_REACHING_H

#include <core/costFunction.h>

/*
 * Performs goal reaching at the desired speed of the agent.
 * CF = ADS*(GP - AP) · AV
 * CF: Cost function, ADS: Agent Desired Speed, AP: Agent Position, GP: Goal Position, AV: Agent current Velocity.
 */
class GoalReaching : public CostFunction
{
 private:
  
 public:
	 const static std::string GetName() { return "GoalReaching"; }
	 const static std::string Name;

	GoalReaching();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world);
  void parseParameters(const CostFunctionParameters & params) override;

  virtual ~GoalReaching();
};

#endif //LIB_GOAL_REACHING_H
