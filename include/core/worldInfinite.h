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

#ifndef LIB_WORLD_INFINITE_H
#define LIB_WORLD_INFINITE_H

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
class WorldInfinite : public WorldBase
{
  public :
  WorldInfinite();

  /*
  * Neighbor search in an infinite world.
  */
  std::vector<PhantomAgent> ComputeNeighbors(Vector2D position, float search_radius, const Agent* queryingAgent) const override;

};

#endif //LIB_WORLD_INFINITE_H
