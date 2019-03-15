/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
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

/**
 * Contains the state of the world (agents and obstacles).
 * Defines the scenario (Infinite, toroidal, etc).
 * Updates agent position and manages collisions.
 */
class WorldToric : public WorldBase
{
	float worldSize_;
public:
	WorldToric();
	std::vector<PhantomAgent> getNeighbours(Vector2D position, float search_radius) override;
	void SetWorldSize(float size);
	
	/*
	* Toric world update, agents loop in the world of size [-worldSize, worldSize] for each axis.
	*/
	virtual void updateAllAgents();
};

#endif //LIB_WORLD_TORIC_H
