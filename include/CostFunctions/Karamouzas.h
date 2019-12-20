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


#ifndef LIB_KARAMOUZAS_H
#define LIB_KARAMOUZAS_H

#include <core/costFunction.h>

/*
 * An implementation of the collision-avoidance cost function proposed by Karamouzas & Overmars
 * in the paper "A velocity-based approach for simulating human collision avoidance" (2010).
 */
class Karamouzas : public CostFunction
{
private:
	float alpha = 5;
	float beta = 0.5;
	float gamma = 1;
	float delta = 1;
	float tMax = 8;

public:
	Karamouzas() : CostFunction() {}
	virtual ~Karamouzas() {}
	const static std::string GetName() { return "Karamouzas"; }

	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;
	void parseParameters(const CostFunctionParameters & params) override;

private:
	float getMaxDeviationAngle(const Agent* agent, const Vector2D& preferredVelocity, const NeighborList& neighbors) const;
};

#endif //LIB_KARAMOUZAS_H
