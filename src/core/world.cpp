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

#include <core/world.h>

World::World()//:
  //agents_(),obstacles_()
{
  //! @warning the parameters used for initializing lqDB are not optimized, it should be determined, yet should work well
  /*lqDB = lqCreateDatabase2D(0, 0, 10000, 10000, 10, 10);
  lqProxies.reserve(agents_.size());
  for (size_t i=0; i<agents_.size(); i++)
  {
    lqClientProxy2D *proxy = new lqClientProxy2D;
    lqInitClientProxy2D(proxy, agents_[i]);
    lqProxies.push_back(proxy);
    lqUpdateForNewLocation(lqDB, proxy, agents_[i]->getPosition().x(), agents_[i]->getPosition().y());
  }*/
  time_ = 0;
}

std::vector<Agent *> World::getNeighboursOfAgent(int agent_id, float search_radius)
{
  std::vector<Agent*> neighbors;
  /*lqMapOverAllObjectsInLocality (lqDB,
                                  agents_[agent_id]->getPosition().x(), agents_[agent_id]->getPosition().y(),
                                  agents_[agent_id]->getVelocity().x(), agents_[agent_id]->getVelocity().y(),
                                  search_radius,
                                  false,
                                  perNeighborCallBackFunction,
                                  (void*)&neighbors);*/

  Vector2D agentPosition = agents_[agent_id]->getPosition();
  for (size_t i = 0; i < agents_.size(); i++)
  {
    Vector2D neighborPosition(agents_[i]->getPosition());
    if (i != agent_id &&
      (neighborPosition - agentPosition).magnitude() < search_radius) 
    {
      neighbors.push_back(agents_[i].get());
    }
  }
  return neighbors;
}

void World::perNeighborCallBackFunction(void *clientObject, float, void *clientQueryState)
{
  std::vector<Agent*> & results = *((std::vector<Agent*>*) clientQueryState);
  results.push_back ((Agent*)clientObject);
}

//Find the nearest neighbor of an agent within a radius
//The behavior is probably incorrect and needs to be fixed
Agent * World::findNearestNeighborWithinRadius(size_t agent_id, const Vector2D& agentPosition, float search_radius)
{
  Agent* nearestNeighbour = NULL;
  double nearestNeighbourDistance = search_radius;

  for (size_t i = 0; i < agents_.size(); i++)
  {
    Vector2D neighborPosition(agents_[i]->getPosition());
    double distance = (neighborPosition - agentPosition).magnitude();
    if (agent_id != i &&
      distance < search_radius &&
      distance < nearestNeighbourDistance)
    {
      nearestNeighbour = agents_[i].get();
      nearestNeighbourDistance = distance;
    }
  }
  return nearestNeighbour;

}



void World::doStep()
{
  time_ += delta_time_;
  for (size_t i = 0; i < agents_.size(); ++i)
  {
	  agents_[i]->runPolicy(this);

    //Updates the LQ database, not needed if no LQ
    /*lqUpdateForNewLocation(lqDB, lqProxies[i], agents_[i]->getPosition().x() + agents_[i]->getNextVelocity().x() * dt, 
                                               agents_[i]->getPosition().y() + agents_[i]->getNextVelocity().y() * dt);
    */

  }

  /*Vector2D agentPosition;
  Vector2D agentVelocity;*/
  for (size_t i = 0; i < agents_.size(); ++i)
  {
    // Check for collision with nearest neighbor
    /*agentPosition = agents_[i]->getPosition();
    agentVelocity = agents_[i]->getNextVelocity();
    if (lqFindNearestNeighborWithinRadius(lqDB,
                                          agentPosition.x() + agentVelocity.x() * dt,
                                          agentPosition.y() + agentVelocity.y() * dt,
                                          agentVelocity.x() * dt, agentVelocity.y() * dt,
                                          agents_[i]->getRadius(),
                                          (void*)agents_[i]) != NULL)*/
    //The behavior of finding the nearest neighbor is probably incorrect
    Vector2D agentNextPosition = agents_[i]->getPosition() + agents_[i]->getNextVelocity() * delta_time_;
    if(findNearestNeighborWithinRadius(i, agentNextPosition, agents_[i]->getRadius()) != NULL)
    {
      // TODO : decide of a strategy in case of collision
      // For now, we do nothing 
      //agents_[i]->setNextVelocity(new Vector2D(0.0, 0.0));
      //lqUpdateForNewLocation(lqDB, lqProxies[i], agentPosition.x(), agentPosition.y());
    }
  }
  updateAllAgents();
}

void World::updateAllAgents()
{
  for (unsigned int i = 0; i < agents_.size(); i++)
  {
    Agent* agent = agents_[i].get();
    agent->setVelocity(agent->getNextVelocity());
    //agent->getNewVelocity();
    agent->setPosition(new Vector2D(agent->getPosition().x() + agent->getVelocity().x() * delta_time_,
                                    agent->getPosition().y() + agent->getVelocity().y() * delta_time_));
  }
}

std::vector<Agent *> World::getAgents() const
{
	std::vector<Agent*> agents;
	for (auto & agent : agents_)
		agents.push_back(agent.get());

    return agents;
}

std::vector<Obstacle *> World::getObstacles() const
{
    return std::vector<Obstacle *>();
}

float World::getTime() const
{
    return time_;
}



float World::getDeltaTime() const
{
  return delta_time_;
}

void World::setDeltaTime(float delta_time)
{
  delta_time_ = delta_time;
}

void World::setIterations(int iterations)
{
  iterations_ = iterations;
}


int World::getIterations() const
{
  return iterations_;
}


Agent* World::createAgent() {
	agents_.push_back(std::make_unique<Agent>());
	Agent* agent = agents_.back().get();
	agent->setID((int)agents_.size() - 1);
	return agent;
}
/*void World::AddAgent(Agent * newagent) {
	agents_.push_back(newagent);
	newagent->setID(agents_.size() - 1);

	//lqClientProxy2D *proxy = new lqClientProxy2D;
	//lqInitClientProxy2D(proxy, newagent);
	//lqProxies.push_back(proxy);
	//lqUpdateForNewLocation(lqDB, proxy, newagent->getPosition().x(), newagent->getPosition().y());
}
*/