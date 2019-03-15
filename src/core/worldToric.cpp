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

#include <core/worldToric.h>

using namespace nanoflann;
using namespace std;

WorldToric::WorldToric() : WorldBase(TORIC)
{
}

/*
* Searches neighbors in a toric world.
*/
std::vector<PhantomAgent> WorldToric::getNeighbours(Vector2D position, float search_radius) {
	vector<PhantomAgent> phantoms;
	vector<Agent*> agents = getNeighboursFlat(position, search_radius);
	for (Agent* agent : agents) {
		phantoms.push_back(PhantomAgent(agent->getPosition(), agent->getVelocity(), agent));
	}
	Vector2D displacement = Vector2D(2*worldSize_, 0);
	if (position.x() - search_radius < worldSize_) {
		agents = getNeighboursFlat(position + displacement, search_radius);
		for (Agent* agent : agents) {
			phantoms.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));
		}
	}
	displacement = Vector2D(-2*worldSize_, 0);
	if (position.x() + search_radius > worldSize_) {
		agents = getNeighboursFlat(position + displacement, search_radius);
		for (Agent* agent : agents) {
			phantoms.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));
		}
	}
	displacement = Vector2D(0, 2*worldSize_);
	if (position.y() - search_radius < worldSize_) {
		agents = getNeighboursFlat(position + displacement, search_radius);
		for (Agent* agent : agents) {
			phantoms.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));
		}
	}
	displacement = Vector2D(0, -2*worldSize_);
	if (position.x() + search_radius > worldSize_) {
		agents = getNeighboursFlat(position + displacement, search_radius);
		for (Agent* agent : agents) {
			phantoms.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));
		}
	}
	return phantoms;
}

void WorldToric::updateAllAgents() {
	for (unsigned int i = 0; i < agents_.size(); i++)
	{
		Agent* agent = agents_[i].get();
		agent->setVelocity(agent->getNextVelocity());
		//agent->getNewVelocity();
		Vector2D nextPosition = agent->getPosition() + agent->getVelocity()*delta_time_;
		if (nextPosition.x() > worldSize_) {
			nextPosition.setX(nextPosition.x() - 2*worldSize_);
		}
		else if (nextPosition.x() < -worldSize_) {
			nextPosition.setX(nextPosition.x() + 2*worldSize_);
		}
		if (nextPosition.y() > worldSize_) {
			nextPosition.setY(nextPosition.y() - 2*worldSize_);
		}
		else if (nextPosition.y() < -worldSize_) {
			nextPosition.setY(nextPosition.y() + 2*worldSize_);
		}
		agent->setPosition(nextPosition);
	}
}

void WorldToric::SetWorldSize(float size) {
	worldSize_ = size;
}

