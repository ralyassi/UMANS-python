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

std::vector<std::shared_ptr<CostFunction> > & Policy::getCostFunctions()
{
    return cost_functions_;
}

int Policy::getCostFunctionCount() const
{
    return (int)cost_functions_.size();
}

Vector2D Policy::getNewVelocity(Agent* agent, WorldBase * world)
{
    /*const Vector2D& CurrentVelocity = agent->getVelocity();
	Vector2D TotalGradient(0, 0);

    for (unsigned int i = 0; i < cost_functions_.size(); i++)
    {
		TotalGradient += cost_functions_[i]->GetGradient(CurrentVelocity, agent, world);
    }

	// the total gradient is an acceleration vector, so it suggests a change in velocity
	Vector2D NewVelocity = CurrentVelocity - TotalGradient * world->getDeltaTime();

	// clamp the velocity to a maximum speed, and return the result
	return NewVelocity.getnormalized()*clamp(NewVelocity.magnitude(), 0.f, agent->getMaximumSpeed());*/
	switch (optimizationMethod_)
	{
	case OptimizationMethod::GRADIENT:
		return getNewVelocityGradient(agent, world);
		break;
	case OptimizationMethod::SAMPLING:
		return getNewVelocitySampling(agent, world);
		break;
	case OptimizationMethod::GLOBAL:
		return getNewVelocityGlobal(agent, world);
		break;
	case OptimizationMethod::ERROR:
	default:
		return Vector2D(0, 0);
		break;
	}
}
Vector2D Policy::getNewVelocityGradient(Agent* agent, WorldBase * world) {
	const Vector2D& CurrentVelocity = agent->getVelocity();
	Vector2D TotalGradient(0, 0);

	for (unsigned int i = 0; i < cost_functions_.size(); i++)
	{
		TotalGradient += cost_functions_[i]->GetGradient(CurrentVelocity, agent, world);
	}

	// the total gradient is an acceleration vector, so it suggests a change in velocity
	Vector2D NewVelocity = CurrentVelocity - TotalGradient * world->getDeltaTime();

	// clamp the velocity to a maximum speed, and return the result
	return NewVelocity.getnormalized()*clamp(NewVelocity.magnitude(), 0.f, agent->getMaximumSpeed());
}
Vector2D Policy::getNewVelocityGlobal(Agent* agent, WorldBase * world) {
	//Implement global approach
	std::cout << "global" << std::endl;
	return Vector2D(0, 0);
}
Vector2D Policy::getNewVelocitySampling(Agent* agent, WorldBase * world) {
	//Implement sampling
	std::cout << "sampling" << std::endl;
	return Vector2D(0, 0);
}

void Policy::addCostFunction(const std::shared_ptr<CostFunction>& costFunction, const CostFunctionParameters &params)
{
	costFunction->parseParameters(params);
	cost_functions_.push_back(costFunction);
}

void Policy::setOptimizationMethod(const OptimizationMethod &method) {
	optimizationMethod_ = method;
}
void Policy::setSamplingParameters(const SamplingParameters &params) {
	samplingParameters_ = params;
}

OptimizationMethod MethodFromString(const std::string &method) {
	if (method == "gradient") {
		return OptimizationMethod::GRADIENT;
	}
	else if (method == "sampling") {
		return OptimizationMethod::SAMPLING;
	}
	else if (method == "global") {
		return OptimizationMethod::GLOBAL;
	}
	else {
		return OptimizationMethod::ERROR;
	}
}
std::string MethodToString(const OptimizationMethod &method) {
	switch (method)
	{
	case OptimizationMethod::GRADIENT:
		return "gradient";
		break;
	case OptimizationMethod::SAMPLING:
		return "sampling";
		break;
	case OptimizationMethod::GLOBAL:
		return "global";
		break;
	default:
		return "error";
		break;
	}
}

BaseCone BaseConeFromString(const std::string &method) {
	if (method == "zero") {
		return BaseCone::ZERO;
	}
	else if (method == "current velocity") {
		return BaseCone::CURRENT_VELOCITY;
	}
	return BaseCone::ERROR;
}
BaseConeDirection BaseConeDirectionFromString(const std::string &method) {
	if (method == "unit") {
		return BaseConeDirection::UNIT;
	}
	else if (method == "current velocity") {
		return BaseConeDirection::CURRENT_VELOCITY;
	}
	else if (method == "preferred velocity") {
		return BaseConeDirection::PREFERRED_VELOCITY;
	}
	return BaseConeDirection::ERROR;
}
SamplingType SamplingTypeFromString(const std::string &method) {
	if (method == "regular") {
		return SamplingType::REGULAR;
	}
	else if (method == "random") {
		return SamplingType::RANDOM;
	}
	return SamplingType::ERROR;
}
SamplingRadius SamplingRadiusFromString(const std::string &method) {
	if (method == "preferred speed") {
		return SamplingRadius::PREFERRED_SPEED;
	}
	else if (method == "maxmium speed") {
		return SamplingRadius::MAXIMUM_SPEED;
	}
	else if (method == "maximum acceleration") {
		return SamplingRadius::MAXIMUM_ACCELERATION;
	}
	return SamplingRadius::ERROR;
}