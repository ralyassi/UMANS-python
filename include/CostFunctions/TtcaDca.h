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


#ifndef LIB_TTCADCA_H
#define LIB_TTCADCA_H

#include <core/costFunction.h>
#include <string>

/*
 * A cost function for collision avoidance using the time and distance to closest approach (ttca, dca),
 * as described in "Gradient-based steering for vision-based crowd simulation algorithms" (Dutra et al. 2017).
 * This algorithm originally simulates the agent's vision via rendering. We use a simple approximation of this.
 *
 * For this cost function, the gradient is well-defined, so it is suitable for gradient-based navigation.
 *
 * Parameters: sigmaTtca, sigmaDca
 */
class TtcaDca : public CostFunction
{
private:
	/*
	 * Parameters of the cost function
	*/
	float sigAngle_goal_ = 2;
	float sigSpeed_goal_ = 3.3f;
	float sigTtca_ = 1.8f;
	float sigDca_ = 0.3f;

    float costForTtcaDca(float ttca, float dca) const;

	float getMovementCost(const Vector2D& velocity, const Agent* agent) const;
	std::pair<float, float> getMovementCostGradient(const Vector2D& velocity, const Agent* agent) const;

public:
	TtcaDca() : CostFunction() {}
	virtual ~TtcaDca() {}
	const static std::string GetName() { return "TtcaDca"; }

	virtual float GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world);
	virtual Vector2D GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world);

	void parseParameters(const CostFunctionParameters & params) override;

};

#endif //LIB_TTCADCA_H
