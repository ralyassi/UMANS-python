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
 * CF: Cost function, ADS: Agent Desired Speed, AV: Agent current Velocity, GD: Agent Goal.
 * In this case, the agent's goal is assumed to be just a directional vector, and not a position in the world.
 */
class DirGoalReaching : public CostFunction
{
private:
	Vector2D getDelta(const Agent* agent) const;

public:
	DirGoalReaching() : CostFunction() {}
	virtual ~DirGoalReaching() {}
	const static std::string GetName() { return "DirectionalGoalReaching"; }

	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;
	virtual Vector2D GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;
};

#endif //LIB_DIRGOAL_REACHING_H
