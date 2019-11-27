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


#ifndef LIB_PLEDESTRIANS_H
#define LIB_PLEDESTRIANS_H

#include <core/costFunction.h>
#include <string>

/*
 * The cost fuction used by the original implementation of PLEdestrians (Guy et al. 2010).
 */
class PLEdestrians : public CostFunction
{
private:
	float w_a = 2.23f; // weight in the cost function
	float w_b = 1.26f;
	float t_min = 0.5f;
	float t_max = 3;

	float maxAcceleration; // implies a maximum difference to the agent's current velocity

public:
	PLEdestrians() : CostFunction() {}
	virtual ~PLEdestrians() {}
	const static std::string GetName() { return "PLEdestrians"; }

	virtual float GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world);

	void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_PLEDESTRIANS_H
