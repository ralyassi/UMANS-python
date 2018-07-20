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

#include <world/world.h>

World::World()//:
    //agents_(),obstacles_()
{
    //! @warning the parameters used for initializing lqDB are not optimized, it should be determined, yet should work well
    lqDB = lqCreateDatabase2D(0, 0, 10000, 10000, 10, 10);
    lqProxies.reserve(agents_.size());
    for (size_t i=0; i<agents_.size(); i++)
    {
        lqClientProxy2D *proxy = new lqClientProxy2D;
        lqInitClientProxy2D(proxy, agents_[i]);
        lqProxies.push_back(proxy);
        lqUpdateForNewLocation(lqDB, proxy, agents_[i]->getPosition().x(), agents_[i]->getPosition().y());
    }
}

std::vector<Agent *> World::getNeighboursOfAgent(int agent_id, float search_radius)
{
    std::vector<Agent*> neighbors;
    lqMapOverAllObjectsInLocality (lqDB,
                                   agents_[agent_id]->getPosition().x(), agents_[agent_id]->getPosition().y(),
                                   agents_[agent_id]->getVelocity().x(), agents_[agent_id]->getVelocity().y(),
                                   search_radius,
                                   false,
                                   perNeighborCallBackFunction,
                                   (void*)&neighbors);
    return neighbors;
}

void World::perNeighborCallBackFunction(void *clientObject, float, void *clientQueryState)
{
    std::vector<Agent*> & results = *((std::vector<Agent*>*) clientQueryState);
    results.push_back ((Agent*)clientObject);
}

void World::doStep()
{
    for(size_t i=0; i<agents_.size(); i++)
    {
        lqUpdateForNewLocation(lqDB, lqProxies[i], agents_[i]->getPosition().x(), agents_[i]->getPosition().y());
    }
}
