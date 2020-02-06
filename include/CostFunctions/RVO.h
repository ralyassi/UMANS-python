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


#ifndef LIB_RVO_H
#define LIB_RVO_H

#include <core/costFunction.h>

/// @ingroup costfunctions
/// <summary>An implementation of the full navigation function proposed by van den Berg et al., 
/// in the paper "Reciprocal velocity obstacles for real-time multi-agent navigation" (2008).</summary>
/// <remarks>Although the %RVO paper describes the navigation problem in a closed mathematical form, 
/// the authors eventually propose a sampling-based implementation. 
/// Thus, our implementation does not contain a closed-form solution for finding the optimal velocity.
///
/// Note: This is *not* the %ORCA method (sometimes referred to as "RVO2") that uses linear programming.
/// 
/// Note: This cost function already includes a goal-reaching component.
/// To reproduce the original method, use this cost function in a sampling-based policy.
/// 
/// ### Definition:
/// cost(v') = w / TimeToCollision(v') + || vPref - v' ||
/// ### Name in XML files:
/// <tt>%RVO</tt>
/// ### Parameters: 
/// <list>
/// <item>w: A weight for one of the two main components of the cost function.</item>
/// </list></remarks>
class RVO : public CostFunction
{
private:
	float w = 1; // weight in the cost function

public:
	RVO() : CostFunction() {}
	virtual ~RVO() {}
	const static std::string GetName() { return "RVO"; }

	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;

	void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_RVO_H
