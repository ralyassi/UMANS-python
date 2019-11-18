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

#include <core/worldBase.h>

using namespace nanoflann;
using namespace std;

WorldType StringToWorldType(std::string type) {
	if (type == "Infinite") {
		return WorldType::INFINITE;
	}
	else if (type == "Toric") {
		return WorldType::TORIC;
	}
	else {
		return WorldType::BASE;
	}
}

WorldBase::WorldBase(WorldType type) : kdtree(2, *this, KDTreeSingleIndexAdaptorParams(10 /*max leaf*/)), type_(type)
  //agents_(),obstacles_()
{
  time_ = 0;
}

std::vector<PhantomAgent> WorldBase::getNeighboursOfAgent(int agent_id, float search_radius) const
{
	return getNeighbours(agents_[agent_id]->getPosition(), search_radius, agents_[agent_id].get());
}

std::vector<Agent*> WorldBase::getNeighboursFlat(Vector2D position, float search_radius, const Agent* queryingAgent) const 
{
	float querypt[2] = { position.x(), position.y() };
	vector<pair<size_t, float> > neighbors;
	SearchParams params; params.sorted = false;
	kdtree.radiusSearch(querypt, search_radius, neighbors, params);

	vector<Agent*> agents;
	for (pair<size_t, float> neighbor : neighbors) 
	{
		Agent* agent = agents_[neighbor.first].get();
		if (queryingAgent == nullptr || agent != queryingAgent)
			agents.push_back(agent);
	}
	return agents;
}

/*std::vector<Agent*> WorldBase::getNeighbours(Vector2D position, float search_radius) {
	float querypt[2] = { position.x(), position.y() };
	vector<pair<size_t, float> > neighbors;
	SearchParams params; params.sorted = false;
	kdtree.radiusSearch(querypt, search_radius, neighbors, params);

	vector<Agent*> agents;
	for (pair<size_t, float> neighbor : neighbors) {
		agents.push_back(agents_[neighbor.first].get());
	}
	return agents;
}*/

//Find the nearest neighbor of an agent within a radius
//TODO: The behavior is probably incorrect and needs to be fixed
Agent * WorldBase::findNearestNeighborWithinRadius(size_t agent_id, const Vector2D& agentPosition, float search_radius) const
{
  Agent* nearestNeighbour = nullptr;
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

void WorldBase::doStep()
{
  kdtree.buildIndex();
  time_ += delta_time_;
  for (size_t i = 0; i < agents_.size(); ++i)
  {
	  agents_[i]->runPolicy(this);
  }

  /*Vector2D agentPosition;
  Vector2D agentVelocity;*/
  /*for (size_t i = 0; i < agents_.size(); ++i)
  {
    // Check for collision with nearest neighbor

    //The behavior of finding the nearest neighbor is probably incorrect
    Vector2D agentNextPosition = agents_[i]->getPosition() + agents_[i]->getNextVelocity() * delta_time_;
    if(findNearestNeighborWithinRadius(i, agentNextPosition, agents_[i]->getRadius()) != nullptr)
    {
      // TODO : decide of a strategy in case of collision
      // For now, we do nothing 
    }
  }*/

  updateAllAgents();
}

void WorldBase::updateAllAgents()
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

std::vector<Agent *> WorldBase::getAgents() const
{
	std::vector<Agent*> agents;
	for (auto & agent : agents_)
		agents.push_back(agent.get());

    return agents;
}

std::vector<Obstacle *> WorldBase::getObstacles() const
{
    return std::vector<Obstacle *>();
}

float WorldBase::getTime() const
{
    return time_;
}

float WorldBase::getDeltaTime() const
{
  return delta_time_;
}

void WorldBase::setDeltaTime(float delta_time)
{
  delta_time_ = delta_time;
}

void WorldBase::setIterations(int iterations)
{
  iterations_ = iterations;
}

int WorldBase::getIterations() const
{
  return iterations_;
}

Agent* WorldBase::createAgent() {
	agents_.push_back(std::make_unique<Agent>());
	Agent* agent = agents_.back().get();
	agent->setID((int)agents_.size() - 1);
	return agent;
}

Agent* WorldBase::getAgent(int id) {
	return agents_[id].get();
}
int WorldBase::getNumAgents() {
	return (int)agents_.size();
}

WorldType WorldBase::getType() {
	return type_;
}

WorldBase::~WorldBase() {

}