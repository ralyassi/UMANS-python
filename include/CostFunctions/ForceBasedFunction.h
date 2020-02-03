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


#ifndef LIB_FORCE_BASED_FUNCTION_H
#define LIB_FORCE_BASED_FUNCTION_H

#include <core/costFunction.h>

/// <summary>An abstract class for a cost function that is based on forces.</summary>
/// <remarks>This class implements GetCost() and GetGradient() in a generic way.
/// In return, it introduces the abstract method ComputeForce() which should compute a 2D force vector. 
/// 
/// If you want to implement a force-based navigation function, consider inheriting from this class:
/// you can then focus on just computing the force itself, and everything else will be handled for you.</remarks>
class ForceBasedFunction : public CostFunction
{
protected:
	/// <summary>The mass of the agent according to this function. Most force-based methods assume unit mass.</summary>
	/// <remarks>This value is used for converting a force to a gradient.
	/// The value corresponds to the XML parameter "agentMass".</remarks> 
	float agentMass = 1;

protected:
	ForceBasedFunction() : CostFunction() {}
	virtual ~ForceBasedFunction() {}

public:
	/// <summary>Computes the cost of a given velocity, in a way that is specific for force-based functions.</summary>
	/// <remarks>In the case of ForceBasedFunction, the cost can easily be derived from the result of ComputeForce().</remarks>
	/// <param name="velocity">The velocity for which the cost is requested; ForceBasedFunction actually does not use this.</param>
	/// <param name="agent">The agent that would use the requested velocity.</param>
	/// <param name="world">The world in which the simulation takes place.</param>
	/// <returns>A floating-point cost, directly derived from the result of ComputeForce().</param>
	virtual float GetCost(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;

	/// <summary>Computes the gradient of the cost, in a way that is specific for force-based functions.</summary>
	/// <remarks>In the case of ForceBasedFunction, the gradient can easily be derived from the result of ComputeForce().</remarks>
	/// <param name="velocity">The velocity for which the cost is requested; ForceBasedFunction actually does not use this.</param>
	/// <param name="agent">The agent that would use the requested velocity.</param>
	/// <param name="world">The world in which the simulation takes place.</param>
	/// <returns>The gradient of the cost function, directly derived from the result of ComputeForce().</param>
	virtual Vector2D GetGradient(const Vector2D& velocity, Agent* agent, const WorldBase * world) const override;
	
	/// <summary>Parses the parameters of the cost function.</summary>
	/// <remarks>By default, ForceBasedFunction loads the "agentMass" parameter, 
	/// along with the parameters of the parent class CostFunction.
	/// Override this method to let it load any additional parameters of your interest.</remarks>
	/// <param name="params">An XML block that contains all parameters of this cost function.</param>
	void parseParameters(const CostFunctionParameters & params) override;

protected:
	/// <summary>Computes and returns a 2D force vector that the agent experiences.</summary>
	/// <remarks>Subclasses of ForceBasedFunction should implement this method.</remarks>
	/// <param name="agent">The agent for which a force is requested.</param>
	/// <param name="world">The world in which the simulation takes place.</param>
	/// <returns>A 2D vector indicating the force that the agent experiences according to a specific model.</returns>
	virtual Vector2D ComputeForce(Agent* agent, const WorldBase* world) const = 0;
};

#endif //LIB_FORCE_BASED_FUNCTION_H
