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

/// @ingroup costfunctions
/// <summary>An implementation of the full navigation function proposed by Dutra et al.,
/// in the paper "Gradient-based steering for vision-based crowd simulation algorithms" (2017).</summary>
/// <remarks>This cost function is based on the the time and distance to closest approach (ttca, dca).
/// The gradient of this function is well-defined, so it is suitable for gradient-based navigation.
/// 
/// In fact, the original algorithm by Dutra et al. uses only the gradient and not the cost itself.
/// Thus, to reproduce the full navigation method, use a policy with gradient-based optimization.
///
/// Note: This cost function already includes a goal-reaching component.
/// To reproduce the original method, use this cost function in a gradient-based policy.
///
/// This algorithm originally simulates the agent's vision via rendering. We use a simple approximation of this.
/// ### Name in XML files:
/// <tt>%TtcaDca</tt>
/// ### Parameters:
/// <list>
///	<item>sigmaTtca, sigmaDca (float): Scalars that define the steepness of two exponential functions in the "collision avoidance" part.</item>
///	<item>sigmaAngle_goal, sigmaSpeed_goal (float): Scalars that define the steepness of the two exponential functions in this cost function.</item>
/// </list>
/// </remarks>
class TtcaDca : public CostFunction
{
private:
	/*
	 * Parameters of the cost function
	*/
	float sigAngle_goal_ = 2;
	float sigSpeed_goal_ = 2;
	float sigTtca_ = 1;
	float sigDca_ = 0.3f;

    float costForTtcaDca(float ttca, float dca) const;

	float getMovementCost(const Vector2D& velocity, const Agent* agent) const;
	std::pair<float, float> getMovementCostGradient(const Vector2D& velocity, const Agent* agent) const;

public:
	TtcaDca() : CostFunction() {}
	virtual ~TtcaDca() {}
	const static std::string GetName() { return "TtcaDca"; }

	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const;
	virtual Vector2D GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const;

	void parseParameters(const CostFunctionParameters & params) override;

};

#endif //LIB_TTCADCA_H
