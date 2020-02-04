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

#ifndef LIB_POLICY_H
#define LIB_POLICY_H

#include "tinyxml2.h"
#include <core/costFunction.h>
#include <tools/vector2D.h>
#include <vector>
#include <memory>
#include <string>

class WorldBase;
class Agent;

struct SamplingParameters
{
	enum class Type { REGULAR, RANDOM };
	static bool TypeFromString(const std::string &method, Type& result);
	
	enum class Base { ZERO, CURRENT_VELOCITY };
	static bool BaseFromString(const std::string &method, Base& result);

	enum class BaseDirection { UNIT, CURRENT_VELOCITY, PREFERRED_VELOCITY };
	static bool BaseDirectionFromString(const std::string &method, BaseDirection& result);

	enum class Radius { PREFERRED_SPEED, MAXIMUM_SPEED, MAXIMUM_ACCELERATION };
	static bool RadiusFromString(const std::string &method, Radius& result);
	
	// Default parameters for sampling:

	Type type = Type::REGULAR;
	Base base = Base::ZERO;
	BaseDirection baseDirection = BaseDirection::CURRENT_VELOCITY;
	Radius radius = Radius::PREFERRED_SPEED;
	float angle = 180;
	int speedSamples = 4;
	int angleSamples = 11;
	int randomSamples = 100;

	/// <summary>Creates a SamplingParameters object with the default settings for approximating global optimization.</summary>
	static SamplingParameters ApproximateGlobalOptimization()
	{
		SamplingParameters params;
		params.type = Type::REGULAR;
		params.base = Base::ZERO;
		params.baseDirection = BaseDirection::UNIT;
		params.radius = Radius::MAXIMUM_SPEED;
		params.angle = 360;
		params.angleSamples = 36;
		params.speedSamples = 5;
		return params;
	}
};

class Policy
{
public:
	enum class OptimizationMethod { GRADIENT, SAMPLING, GLOBAL };
	static bool OptimizationMethodFromString(const std::string &method, OptimizationMethod& result);

private:
	/// A weighted list of cost functions.
	CostFunctionList cost_functions_;

	OptimizationMethod optimizationMethod_ = OptimizationMethod::GRADIENT;
	SamplingParameters samplingParameters_;
	float relaxationTime_ = 0;
	float contactForceScale_ = 5000;

public:
	Policy(OptimizationMethod method, SamplingParameters params) : optimizationMethod_(method), samplingParameters_(params) {}

	Vector2D getNewVelocity(Agent* agent, WorldBase * world);
	Vector2D getNewVelocityGradient(Agent* agent, WorldBase * world);
	Vector2D getNewVelocityGlobal(Agent* agent, WorldBase * world);
	Vector2D getNewVelocitySampling(Agent* agent, WorldBase * world, const SamplingParameters& params);

	Vector2D computeContactForces(Agent* agent, WorldBase * world);

	void addCostFunction(const std::shared_ptr<CostFunction>& costFunction, const CostFunctionParameters &params);

	size_t getNumberOfCostFunctions() const { return cost_functions_.size(); }

	/// <summary>Finds and returns the range of interaction of this policy.</summary>
	/// <remarks>This is the largest "range" value among all cost functions in this policy.
	/// It is the radius (in meters) that the agent should use for its nearest-neighbor query.</remarks>
	float getInteractionRange() const;

	inline void setRelaxationTime(float t) { relaxationTime_ = t; }
	inline float getRelaxationTime() const { return relaxationTime_; }

	inline void setContactForceScale(float s) { contactForceScale_ = s; }
	inline float getContactForceScale() const { return contactForceScale_; }
};


#endif //LIB_POLICY_H
