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
 * Performs collision avoidance by maximising two thing:
 *  - Time to closest approach => ttca
 *  - Distance to closest approach => dca
 *
 *  At a given time, if two agents A and B are moving in a 2D plane 
 *  with a speed Va and Vb respectively, then if they keep this speed
 *  fixed, there will be a time in the future called ttca when they are at the closest
 *  distance from each other, called dca.
 *
 *  This cost function maximise those 2 metrics together.
 *	Parameters: sigmaTtca, sigmaDca
 */
class TtcaDca : public CostFunction
{
	/*
	 * Parameters of the cost function
	*/
	float sigTtca_ = 2;
	float sigDca_ = 0.5;
 private:
     Vector2D GradDca();
     Vector2D GradTtca();
     float Cost(float ttca, float dca);

  
 public:
	
	const static std::string GetName() { return "TtcaDca"; }
    /*
     * Name of the cost function, to be used in configuration file
     */
    const static std::string Name;

	TtcaDca();
	virtual ~TtcaDca(){};

    bool setSigTtca(float sigTtca);
    bool setSigDca(float sigDca);
    inline float getSigDca(){ return sigDca_; }
    inline float getSigTtca(){ return sigTtca_; }
  
  /**
   * Computes the value and gradient of the cost function.
   * Return the values to the policy to update the agent.
   */
  virtual CostFunctionValues GetCostFunctionGradient(Agent* agent, WorldBase * world);
  void parseParameters(const CostFunctionParameters & params) override;
};

#endif //LIB_TTCADCA_H
