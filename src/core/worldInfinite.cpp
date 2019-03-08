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

#include <core/worldInfinite.h>

using namespace nanoflann;
using namespace std;

WorldInfinite::WorldInfinite() : WorldBase(INFINITE)
{
}

std::vector<Agent*> WorldInfinite::getNeighbours(Vector2D position, float search_radius) {
	float querypt[2] = { position.x(), position.y() };
	vector<pair<size_t, float> > neighbors;
	SearchParams params; params.sorted = false;
	kdtree.radiusSearch(querypt, search_radius, neighbors, params);

	vector<Agent*> agents;
	for (pair<size_t, float> neighbor : neighbors) {
		agents.push_back(agents_[neighbor.first].get());
	}
	return agents;
}

