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

/*
 * Implements the inter-agent forces of the Social Forces algorithm (Helbing and Molnar, 1995).
 * Parameters: dt, scale, sigma
 */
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
