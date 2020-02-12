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

#include <core/worldInfinite.h>

using namespace nanoflann;
using namespace std;

WorldInfinite::WorldInfinite() : WorldBase(INFINITE)
{
}

NeighborList WorldInfinite::ComputeNeighbors(const Vector2D& position, float search_radius, const Agent* queryingAgent) const
{
	const auto& agents = computeNeighboringAgents_Flat(position, search_radius, queryingAgent);
	vector<PhantomAgent> phantoms;
	for (const Agent* agent : agents)
		phantoms.push_back(PhantomAgent(agent->getPosition(), agent->getVelocity(), agent));

	return { phantoms, computeNeighboringObstacles_Flat(position, search_radius) };
}

