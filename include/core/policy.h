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

#ifndef LIB_POLICY_H
#define LIB_POLICY_H

#include "tinyxml2.h"
#include <core/costFunction.h>
#include <tools/vector2D.h>
#include <vector>
#include <memory>

class WorldBase;
class Agent;

class Policy {
 private:
  std::vector<std::shared_ptr<CostFunction> > cost_functions_;
  //std::vector<double> parameters_;

 public:
  Vector2D getNewVelocity(Agent* agent, WorldBase * world);

  void addCostFunction(const std::shared_ptr<CostFunction>& costFunction, const CostFunctionParameters &params);

  //std::vector<double> getParameters() const;
  std::vector<std::shared_ptr<CostFunction> > & getCostFunctions();
  int getCostFunctionCount() const;
};


#endif //LIB_POLICY_H
