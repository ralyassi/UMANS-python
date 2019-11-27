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

#ifndef LIB_COST_FUNCTION_H
#define LIB_COST_FUNCTION_H
#include "tools/xmlparser.h"
#include <tools/vector2D.h>
#include <string>
#include <map>

class WorldBase;
class Agent;
class CostFunction;
struct SamplingParameters;
struct PhantomAgent;

typedef std::vector<PhantomAgent> NeighborList;
typedef std::vector<std::shared_ptr<CostFunction> > CostFunctionList;

const float MaxFloat = std::numeric_limits<float>::max();

/*
*
* To create a new cost function you need to create a new class and derive it (public inheritance) from CostFunction.
The function you need to add is const static std::string GetName(). This function must return the name that identifies the function in configuration files.
Then, the function GetCostFunctionGradient(Agent* agent, WorldBase * world) must be overrided implementing the gradient computation to update the agent’s speed.
If your function depends on parameters you can implement the function parseParameters(tinyxml2::XMLElement*  v) to read them from the configuration file. 
Finally in a cpp file you must add REGISTER_COST_FUNCTION(MyNewFunction) 

Example:
  MyNewFunction.h
  
  class MyNewFunction : public CostFunction {
  public:
    MyNewFunction() : CostFunction() {}
	virtual ~MyNewFunction() {}
	const static std::string GetName() { return "MyNewFunctionName"; }

	float GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world) const override;

	// optional:
	Vector2D GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world) const override;

	// optional: 
	void parseParameters(const CostFunctionParameters & params) override;
  };
  
  MyNewFunction.cpp

  #include <CostFunctions/MyNewFunction.h>

  float MyNewFunction::GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase * world) {
	//Implementation
  }

  Vector2D MyNewFunction::GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase * world) {
	//Implementation
  }

  void MyNewFunction::parseParameters(const CostFunctionParameters & params) {
	//Implementation
  }

  REGISTER_COST_FUNCTION(MyNewFunction)
*
*
*
*
*/
class CostFunction
{
protected:
	float range_ = 10; // range of interaction. Typically the range for neighbor search
	float coefficient_ = 1;

	// Cached lists of nearest neighbors for agents.
	// This prevents having to do the same nearest-neighbor query many times.
	std::map<int, std::pair<float, NeighborList>> neighborsOfAgents;
  
public:
  CostFunction();

  /**
   * Computes the cost of a given velocity.
   */
  virtual float GetCost(const Vector2D& velocity, const Agent* agent, const WorldBase* world) = 0;

  /**
   * Computes the gradient of the cost function at a given velocity.
   * By default, this uses sampling to approximate the gradient.
   * Subclasses of CostFunction may choose to implement something more specific (e.g. a closed-form gradient).
   */
  virtual Vector2D GetGradient(const Vector2D& velocity, const Agent* agent, const WorldBase* world);

  /**
   * Computes the global minimum of the cost function, i.e. the velocity with minimum cost.
   * By default, this uses sampling to approximate the global minimum.
   * Subclasses of CostFunction may choose to implement a better (e.g. closed-form) solution.
   */
  virtual Vector2D GetGlobalMinimum(const Agent* agent, const WorldBase* world);

  /**
   * Uses sampling to approximate the global minimum of a list of cost functions.
   * This function tries out several candidate velocities (sampled according to 'params'), 
   * computes the total cost for each candidate (combining all functions in 'costFunctions'), 
   * and returns the velocity with the lowest cost.
  */
  static Vector2D ApproximateGlobalMinimumBySampling(const Agent* agent, const WorldBase* world, 
	  const SamplingParameters& params, const CostFunctionList& costFunctions);

  /**
   * Parses the parameters of the cost function.
  */
  virtual void parseParameters(const CostFunctionParameters & params);

  virtual ~CostFunction();

protected:

	/* Computes (or re-uses) the list of neighboring agents, based on this cost function's "radius" parameter. 
	 * Whenever possible, please use this function instead of world->getNeighborsOfAgent(), 
	 * to prevent repeating the same query.
	*/
	const NeighborList& GetNeighborsOfAgent(const Agent* agent, const WorldBase* world);

	int SolveQuadraticEquation(float a, float b, float c, float& answer1, float& answer2) const;

	/* Computes the expected time to collision of two disk-shaped agents with two hypothetical velocities. */
	float ComputeTimeToCollision(
		const float radius1, const Vector2D& position1, const Vector2D& velocity1, 
		const float radius2, const Vector2D& position2, const Vector2D& velocity2) const;

	/* Computes the expected time to the first collision with a set of neighboring agents. */
	float ComputeTimeToFirstCollision(
		const float radius, const Vector2D& position, const Vector2D& velocity, 
		const NeighborList& neighbors, bool ignoreCurrentCollisions = true) const;

	/* Computes the expected time at which the distance between two agents is minimal, and the value of this distance. */
	std::pair<float, float> ComputeTimeAndDistanceToClosestApproach(
		const float radius1, const Vector2D& position1, const Vector2D& velocity1,
		const float radius2, const Vector2D& position2, const Vector2D& velocity2) const;
};

#endif //LIB_COST_FUNCTION_H
