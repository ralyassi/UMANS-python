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

#include <CostFunctions/ForceBasedFunction.h>

/*
 * A force that attracts the agents towards its goal, as used by the Social Forces method (1995) and other force-based methods.
 * Definition: F = (agent.preferredVelocity - agent.currentVelocity) / attraction_relaxationTime.
 * Parameters: attraction_relaxationTime.
 */
class GoalReachingForce : public ForceBasedFunction
{
private:
	float attraction_relaxationTime = 0.5f;

public:
	GoalReachingForce() : ForceBasedFunction() {}
	virtual ~GoalReachingForce() {}
	const static std::string GetName() { return "GoalReachingForce"; }

	void parseParameters(const CostFunctionParameters & params) override;

protected:
	virtual Vector2D ComputeForce(Agent* agent, const WorldBase* world) const override;
};

#endif //LIB_GOAL_REACHING_H
