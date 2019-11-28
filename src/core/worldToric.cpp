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

#include <core/worldToric.h>

using namespace nanoflann;
using namespace std;

WorldToric::WorldToric() : WorldBase(TORIC)
{
}

void WorldToric::getNeighbours_displaced(Vector2D position, Vector2D displacement, float search_radius, const Agent* queryingAgent,
	std::vector<PhantomAgent>& result) const
{
	const vector<Agent*>& agents = getNeighboursFlat(position + displacement, search_radius, queryingAgent);
	for (Agent* agent : agents)
		result.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));
}

/*
* Searches neighbors in a toric world.
*/
std::vector<PhantomAgent> WorldToric::getNeighbours(Vector2D position, float search_radius, const Agent* queryingAgent) const 
{
	// TODO: This function may be incorrect if the agent is close to a *corner*.
	// I have the feeling there should be up to 9 queries here, instead of 5.

	vector<PhantomAgent> phantoms;
	getNeighbours_displaced(position, Vector2D(0, 0), search_radius, queryingAgent, phantoms);

	if (position.x() - search_radius < worldSize_)
		getNeighbours_displaced(position, Vector2D(2 * worldSize_, 0), search_radius, queryingAgent, phantoms);
	
	if (position.x() + search_radius > worldSize_)
		getNeighbours_displaced(position, Vector2D(-2 * worldSize_, 0), search_radius, queryingAgent, phantoms); 
	
	if (position.y() - search_radius < worldSize_)
		getNeighbours_displaced(position, Vector2D(0, 2 * worldSize_), search_radius, queryingAgent, phantoms);

	if (position.x() + search_radius > worldSize_)
		getNeighbours_displaced(position, Vector2D(0, -2 * worldSize_), search_radius, queryingAgent, phantoms);

	return phantoms;
}

void WorldToric::updateAllAgents()
{
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); i++)
	{
		Agent* agent = agents_[i].get();
		agent->setVelocity(agent->getNextVelocity());
		
		// compute the new position (forward Euler integration)
		Vector2D nextPosition = agent->getPosition() + agent->getVelocity()*delta_time_;

		// check if the agent has crossed the bounding rectangle, warp it to the other side
		if (nextPosition.x() > worldSize_)
			nextPosition.setX(nextPosition.x() - 2*worldSize_);
		else if (nextPosition.x() < -worldSize_)
			nextPosition.setX(nextPosition.x() + 2*worldSize_);
		if (nextPosition.y() > worldSize_)
			nextPosition.setY(nextPosition.y() - 2*worldSize_);
		else if (nextPosition.y() < -worldSize_)
			nextPosition.setY(nextPosition.y() + 2*worldSize_);

		// apply the position
		agent->setPosition(nextPosition);
	}
}

void WorldToric::SetWorldSize(float size) {
	worldSize_ = size;
}

