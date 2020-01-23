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

#ifndef LIB_AGENT_INTERACTION_FORCES_H
#define LIB_AGENT_INTERACTION_FORCES_H

#include <CostFunctions/ForceBasedFunction.h>

/*
 * An abstract class for a force-based function that computes a force per neighboring agent and sums them up.
 * The specific force per neighbor needs to be filled in by a child class, in the method ComputeAgentInteractionForce().
 */
class AgentInteractionForces : public ForceBasedFunction
{
public:
	AgentInteractionForces() : ForceBasedFunction() {}
	virtual ~AgentInteractionForces() {}

protected:
	virtual Vector2D ComputeForce(Agent* agent, const WorldBase* world) const override;
	virtual Vector2D ComputeAgentInteractionForce(const Agent* agent, const PhantomAgent& other) const = 0;
};

#endif //LIB_AGENT_INTERACTION_FORCE_H
