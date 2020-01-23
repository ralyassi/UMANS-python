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
#include "tools/xmlparser.h"
#include <core/policy.h>
#include <core/agent.h>
#include <core/worldBase.h>

/*std::vector<double> Policy::getParameters() const
{
    return parameters_;
}*/

float Policy::getInteractionRange() const
{
	float range = 0;
	for (const auto& costFunction : cost_functions_)
		range = std::max(range, costFunction.first->GetRange());
	
	return range;
}

Vector2D Policy::getNewVelocity(Agent* agent, WorldBase * world)
{
	if (agent->ComputePreferredVelocity().isZero())
		return Vector2D(0, 0);

	// compute a new velocity using a certain optimization method
	Vector2D newVelocity;
    switch (optimizationMethod_)
	{
	case OptimizationMethod::GRADIENT:
		newVelocity = getNewVelocityGradient(agent, world);
		break;
	case OptimizationMethod::SAMPLING:
		newVelocity = getNewVelocitySampling(agent, world, samplingParameters_);
		break;
	case OptimizationMethod::GLOBAL:
		newVelocity = getNewVelocityGlobal(agent, world);
		break;
	case OptimizationMethod::ERROR:
	default:
		newVelocity = Vector2D(0, 0);
		break;
	}

	// apply a relaxation time?
	if (relaxationTime_ <= 0)
		return newVelocity;
	else
	{
		const Vector2D& currentVelocity = agent->getVelocity();
		Vector2D acceleration = (newVelocity - currentVelocity) / relaxationTime_;
		return currentVelocity + acceleration * world->getDeltaTime();
	}
}

/// Computes a new velocity for an agent by following the gradient of one or more cost functions.
Vector2D Policy::getNewVelocityGradient(Agent* agent, WorldBase * world)
{
	const Vector2D& CurrentVelocity = agent->getVelocity();
	Vector2D TotalGradient(0, 0);

	// sum up the gradient of all cost functions
	for (auto& costFunction : cost_functions_)
		TotalGradient += costFunction.second * costFunction.first->GetGradient(CurrentVelocity, agent, world);

	// the total gradient is an acceleration vector, so it suggests a change in velocity

	// clamp to a maximum acceleration
	const Vector2D& acceleration = clamp(-TotalGradient, agent->getMaximumAcceleration());

	const Vector2D& NewVelocity = CurrentVelocity + acceleration * world->getDeltaTime();
	
	// clamp the velocity to a maximum speed, and return the result
	return clamp(NewVelocity, agent->getMaximumSpeed());
}

/// Computes a new velocity for an agent by finding the global minimum of a cost function.
Vector2D Policy::getNewVelocityGlobal(Agent* agent, WorldBase * world)
{
	//std::cout << "global" << std::endl;
	
	// Note: True global optimization only works if this policy has a single cost function, 
	// because it requires a closed-form solution that has to be implemented per function.
	// If no such closed-form solution is given (or if there are multiple cost functions), we have to resort to sampling.

	return cost_functions_.size() == 1
		? cost_functions_[0].first->GetGlobalMinimum(agent, world)
		: getNewVelocitySampling(agent, world, SamplingParameters::ApproximateGlobalOptimization());
}

/// Computes a new velocity for an agent by approaching the global minimum of a cost function via sampling.
Vector2D Policy::getNewVelocitySampling(Agent* agent, WorldBase * world, const SamplingParameters& params)
{
	//std::cout << "sampling" << std::endl;
	return CostFunction::ApproximateGlobalMinimumBySampling(agent, world, params, cost_functions_);
}

Vector2D Policy::computeContactForces(Agent* agent, WorldBase * world)
{
	Vector2D totalForce(0, 0);

	if (contactForceScale_ > 0)
	{
		// check all colliding agents
		for (const auto& neighbor : agent->getNeighbors())
		{
			const auto& diff = agent->getPosition() - neighbor.position;
			const float intersectionDistance = agent->getRadius() + neighbor.realAgent->getRadius() - diff.magnitude();
			if (intersectionDistance > 0)
			{
				const auto& F = diff.getnormalized() * (contactForceScale_ * intersectionDistance);
				totalForce += F;
			}
		}
	}

	return totalForce;
}

void Policy::addCostFunction(const std::shared_ptr<CostFunction>& costFunction, const CostFunctionParameters &params)
{
	float coefficient = 1;
	params.ReadFloat("coeff", coefficient);
	costFunction->parseParameters(params);
	cost_functions_.push_back({ costFunction, coefficient });
}

void Policy::setOptimizationMethod(const OptimizationMethod &method)
{
	optimizationMethod_ = method;
}

void Policy::setSamplingParameters(const SamplingParameters &params)
{
	samplingParameters_ = params;
}

OptimizationMethod OptimizationMethodFromString(const std::string &method)
{
	if (method == "gradient")
		return OptimizationMethod::GRADIENT;
	if (method == "sampling")
		return OptimizationMethod::SAMPLING;
	if (method == "global")
		return OptimizationMethod::GLOBAL;
	
	return OptimizationMethod::ERROR;
}

SamplingBase SamplingBaseFromString(const std::string &method)
{
	if (method == "zero")
		return SamplingBase::ZERO;
	if (method == "current velocity") 
		return SamplingBase::CURRENT_VELOCITY;

	return SamplingBase::ERROR;
}

SamplingBaseDirection SamplingBaseDirectionFromString(const std::string &method)
{
	if (method == "unit")
		return SamplingBaseDirection::UNIT;
	if (method == "current velocity")
		return SamplingBaseDirection::CURRENT_VELOCITY;
	if (method == "preferred velocity")
		return SamplingBaseDirection::PREFERRED_VELOCITY;

	return SamplingBaseDirection::ERROR;
}

SamplingType SamplingTypeFromString(const std::string &method)
{
	if (method == "regular")
		return SamplingType::REGULAR;
	if (method == "random")
		return SamplingType::RANDOM;

	return SamplingType::ERROR;
}

SamplingRadius SamplingRadiusFromString(const std::string &method)
{
	if (method == "preferred speed")
		return SamplingRadius::PREFERRED_SPEED;
	if (method == "maximum speed")
		return SamplingRadius::MAXIMUM_SPEED;
	if (method == "maximum acceleration")
		return SamplingRadius::MAXIMUM_ACCELERATION;
	
	return SamplingRadius::ERROR;
}