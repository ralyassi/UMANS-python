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

/// @ingroup costfunctions
/// <summary>A force that attracts the agents towards its goal, as used by the Social Forces method (1995) and many other force-based methods.</summary>
/// <remarks>
/// ### Definition:
/// F = (agent.preferredVelocity - agent.currentVelocity) / attraction_relaxationTime.
/// ### Name in XML files:
/// <tt>%GoalReachingForce</tt>
/// ### Parameters: 
/// <list>
/// <item>attraction_relaxationTime (float): The relaxation time used for interpolating between the preferred and current velocity.
/// A higher value implies that the agent will be steered towards its goal more gradually.</item>
/// </list></remarks>
class GoalReachingForce : public ForceBasedFunction
{
private:
	float attraction_relaxationTime = 0.5f;

public:
	GoalReachingForce() : ForceBasedFunction() {}
	virtual ~GoalReachingForce() {}
	const static std::string GetName() { return "GoalReachingForce"; }

	/// <summary>Parses the parameters of the cost function.</summary>
	/// <remarks>In addition to the parameters of ForceBasedFunction, 
	/// this class also loads the "attraction_relaxationTime" parameter.</remarks>
	/// <param name="params">An XML block that contains all parameters of this cost function.</param>
	void parseParameters(const CostFunctionParameters & params) override;

protected:
	/// <summary>Computes a 2D force vector that steers the agent towards its preferred velocity.</summary>
	/// <param name="agent">The agent for which a force is requested.</param>
	/// <param name="world">The world in which the simulation takes place.</param>
	/// <returns>A force vector that steers the agent towards its preferred velocity.</returns>
	virtual Vector2D ComputeForce(Agent* agent, const WorldBase* world) const override;
};

#endif //LIB_GOAL_REACHING_H
