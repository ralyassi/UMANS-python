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

#ifndef LIB_POWER_LAW_H
#define LIB_POWER_LAW_H

#include <CostFunctions/AgentInteractionForces.h>
#include <string>

/*
 * Implements the navigation method described in the paper
 * "Universal Power Law Governing Pedestrian Interactions" (Karamouzas et al. 2014).
 * Parameters: tau0
 */
class PowerLaw : public AgentInteractionForces
{
private:
	float k = 1.5f;
	float tau0 = 3;

public:
	PowerLaw() : AgentInteractionForces() {}
	virtual ~PowerLaw() {}
	const static std::string GetName() { return "PowerLaw"; }

	void parseParameters(const CostFunctionParameters & params) override;

protected:
	virtual Vector2D ComputeAgentInteractionForce(const Agent* agent, const PhantomAgent& other) const override;
};

#endif //LIB_POWER_LAW_H
