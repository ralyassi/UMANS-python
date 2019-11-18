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

#include <core/costFunction.h>

/*
 * Implements social forces algorithm for collision avoidance and goal reaching at once.
 * Parameters: AtractionForce, RepulsionForce, sigma
 */
class SocialForces : public CostFunction
{
private:
	float AttractorForce = 1;
	float RepulsionForce = 3;
	float sigma = 0.3f;

public:
	SocialForces() : CostFunction() {}
	virtual ~SocialForces() {}
	const static std::string GetName() { return "SocialForces"; }

	virtual float GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world);
	virtual Vector2D GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world);

	void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_SOCIAL_FORCES_H
