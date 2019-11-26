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
#include "tinyxml2.h"
#include <core/costFunction.h>
#include <core/worldBase.h>

const float MaxFloat = std::numeric_limits<float>::max();

CostFunction::CostFunction()
//: agentId_(0),
//sigMovementCost_(1.0),
//lambdaMovementCost_(1.0)
{}

CostFunction::~CostFunction() {

}

Vector2D CostFunction::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase* world)
{
	// TODO: Implement numerical gradient?
	return Vector2D(0,0);
}

Vector2D CostFunction::GetGlobalMinimum(const Agent* agent, const WorldBase* world)
{
	// By default, we approximate the global optimum via sampling.
	const auto& params = SamplingParameters::ApproximateGlobalOptimization();

	// TODO: Implement the actual sampling
	return Vector2D(0, 0);
}

void CostFunction::parseParameters(const CostFunctionParameters & params)
{
	params.ReadFloat("coeff", coefficient_);
	params.ReadFloat("range", range_);
}

// Solves a quadratic equation of the form ax^2 + bx + c = 0.
// Returns the number of solutions, and possibly fills in answer1 and answer2 depending on the number of solutions.
int solveQuadraticEquation(float a, float b, float c, float& answer1, float& answer2)
{
	const float D = b * b - 4 * a*c;
	if (D < 0)
		return 0;
	if (D == 0)
	{
		answer1 = -b / 2 * a;
		return 1;
	}
	else
	{
		const float minusBdiv2A = -b / (2 * a);
		const float sqrtDdiv2A = sqrt(D) / (2 * a);
		answer1 = minusBdiv2A + sqrtDdiv2A;
		answer2 = minusBdiv2A - sqrtDdiv2A;
		return 2;
	}
}

float CostFunction::ComputeTimeToCollision(
	const float radius1, const Vector2D& position1, const Vector2D& velocity1,
	const float radius2, const Vector2D& position2, const Vector2D& velocity2) const
{
	const Vector2D PDiff(position1 - position2);
	const float Radii = radius1 + radius2;
	const float RadiiSq = Radii * Radii;

	// is there already a collision now?
	if (PDiff.sqrMagnitude() <= RadiiSq)
		return 0;
	
	const Vector2D VDiff(velocity1 - velocity2);

	// To find out at what time the two moving disks first intersect, we must solve the following equation:
	//      dist(p1 + v1*t, p2 + v2*t) = r1 + r2
	// =>   || PDiff + VDiff*t || = Radii
	// =>   || PDiff + VDiff*t ||^2 = Radii^2
	// =>   V.x^2*t^2 + 2*P.x*V.x*t + P.x^2 + (same for .y) = R^2
	// =>   (V.x*V.x + V.y*V.y) * t^2 + 2*(P.x*V.x + P.y*V.y) * t + (P.x*P.x + P.y*P.y) = R^2
	// =>   (V.V)*t^2 + 2*(P.)*t + (P.P) = R^2
	const float a = VDiff.dot(VDiff);
	const float b = 2 * PDiff.dot(VDiff);
	const float c = PDiff.dot(PDiff) - RadiiSq;

	float t1 = MaxFloat, t2 = MaxFloat;
	const int nrSolutions = solveQuadraticEquation(a, b, c, t1, t2);

	// ignore solutions that lie in the past
	if (t1 < 0) t1 = MaxFloat;
	if (t2 < 0) t2 = MaxFloat;

	// choose the solution that occurs first; could be MaxDouble if there are no solutions
	return std::min(t1, t2);
}

std::pair<float, float> CostFunction::ComputeTimeAndDistanceToClosestApproach(
	const float radius1, const Vector2D& position1, const Vector2D& velocity1,
	const float radius2, const Vector2D& position2, const Vector2D& velocity2) const
{
	const Vector2D dp(position2 - position1);
	const Vector2D dv(velocity2 - velocity1);

	// Source: Dutra et al, "Gradient-based steering for vision-based crowd simulation algorithms", 2016.
	float ttca = (dv.sqrMagnitude() == 0 ? 0 : -dp.dot(dv) / dv.sqrMagnitude());
	float dca = (dp + dv * ttca).magnitude() - radius1 - radius2;

	return { ttca, dca };
}