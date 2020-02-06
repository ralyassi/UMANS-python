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


#ifndef LIB_SOCIAL_FORCES_H
#define LIB_SOCIAL_FORCES_H

#include <CostFunctions/AgentInteractionForces.h>

/// @ingroup costfunctions
/// <summary>An implementation of the collision-avoidance force proposed by Helbing and Molnar,
/// in the paper "Social force model for pedestrian dynamics" (1995).</summary>
/// <remarks>
/// This paper defines a force per neighboring agent, and thus the implementation inherits from AgentInteractionForces.
///
/// Note: This cost function does *not* include a goal-reaching component. 
/// To reproduce the full navigation method, use a gradient-based policy that combines this force with GoalReachingForce.
///
/// ### Name in XML files:
/// <tt>%SocialForcesAvoidance</tt>
/// ### Parameters:
/// <list>
/// <item>dt (float): A time window parameter used in force calculations. It does not have a very intuitive meaning.</item>
/// <item>scale (float): A scaling factor for the overall force.</item>
/// <item>sigma (float): Determines the steepness of the exponential function defining the inter-agent force.</item>
/// </list>
/// </remarks>
class SocialForcesAvoidance : public AgentInteractionForces
{
private:
	float dt = 1;
	float scale = 2.1f;
	float sigma = 0.3f;

public:
	SocialForcesAvoidance() : AgentInteractionForces() {}
	virtual ~SocialForcesAvoidance() {}
	const static std::string GetName() { return "SocialForcesAvoidance"; }

protected:
	virtual Vector2D ComputeAgentInteractionForce(const Agent* agent, const PhantomAgent& other) const override;
	void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_SOCIAL_FORCES_H
