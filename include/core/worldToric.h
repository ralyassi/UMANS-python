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

#ifndef LIB_WORLD_TORIC_H
#define LIB_WORLD_TORIC_H

#include <vector>
#include <memory>
#include "core/agent.h"
#include "core/obstacle.h"
#include "core/worldBase.h"

#include "tools/vector2D.h"
#include <nanoflann.hpp>

/// <summary>An implementation of WorldBase that treats the world as a torus, i.e. with horizontal and vertical wrap-around.</summary>
/// <remarks>The world can be interpreted as a rectangle with a certain width and height, 
/// where any agent that goes out of bounds re-appears on the other side. 
/// This wrap-around effect also affects nearest-neighbor queries.</remarks>
class WorldToric : public WorldBase
{
private:
	float width_;
	float height_;

public:
	/// <summary>Creates a WorldToric object with the given width and height.</summary>
	/// <param name="width">The width of the world, in meters.</param>
	/// <param name="height">The height of the world, in meters.</param>
	WorldToric(float width, float height);

	/// <summary>WorldToric's version of ComputeNeighbors().
	/// It performs multiple nearest-neighbor queries to account for the world's wrap-around effect.</summary>
	NeighborList ComputeNeighbors(const Vector2D& position, float search_radius, const Agent* queryingAgent) const override;
	
	/// <summary>WorldToric's version of DoStep_MoveAllAgents(). 
	/// It moves all agents forward and then possibly teleports them to the other end of the world, to simulate a wrap-around effect.</summary>
	virtual void DoStep_MoveAllAgents() override;

private:
	void computeNeighbors_Displaced(const Vector2D& position, const Vector2D& displacement, float search_radius, const Agent* queryingAgent,
		std::vector<PhantomAgent>& result) const;
};

#endif //LIB_WORLD_TORIC_H
