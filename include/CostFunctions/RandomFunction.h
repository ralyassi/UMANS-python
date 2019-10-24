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


#ifndef LIB_RANDOM_FUNCTION_H
#define LIB_RANDOM_FUNCTION_H

#include <core/costFunction.h>
#include <random>
/*
 * Generates a random value in the range [-1, 1]. 
 * Useful to add noise to break symetries.
 */
class RandomFunction : public CostFunction
{
 private:
	 std::default_random_engine RNGengine;
	 std::uniform_real_distribution<float> RNGdistribution;
 public:
	 const static std::string GetName() { return "RandomFunction"; }
	 int RNGSeed = 0;

	 const static std::string Name;

	 RandomFunction();
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world);
  void parseParameters(const CostFunctionParameters & params) override;

  virtual ~RandomFunction();
};

#endif //LIB_RANDOM_FUNCTION_H
