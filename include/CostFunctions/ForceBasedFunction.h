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


#ifndef LIB_FORCE_BASED_FUNCTION_H
#define LIB_FORCE_BASED_FUNCTION_H

#include <core/costFunction.h>

/*
 * An abstract class for cost functions that are based on forces.
 */
class ForceBasedFunction : public CostFunction
{
protected:
	float agentMass = 1; // assume unit mass
	float attraction_relaxationTime = 0.5f;

public:
	ForceBasedFunction() : CostFunction() {}
	virtual ~ForceBasedFunction() {}

	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;
	virtual Vector2D GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;

protected:
	Vector2D ComputeForce(Agent* agent, const WorldBase* world) const;

	virtual Vector2D ComputeAttractionForce(const Agent* agent) const;
	virtual Vector2D ComputeRepulsionForce(const Agent* agent, const PhantomAgent& other) const = 0;

	void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_FORCE_BASED_FUNCTION_H
