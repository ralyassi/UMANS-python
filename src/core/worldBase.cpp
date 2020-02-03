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
#include <omp.h>

using namespace nanoflann;
using namespace std;

WorldType StringToWorldType(std::string type)
{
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

WorldBase::WorldBase(WorldType type) : type_(type)
{
	time_ = 0;
	agentKDTree = nullptr;
	setNumberOfThreads(1);
	nextUnusedAgentID = 0;
}

void WorldBase::setNumberOfThreads(int nrThreads)
{
	omp_set_num_threads(nrThreads);
}

void WorldBase::addPolicy(int id, Policy* policy)
{
	policies_[id] = policy;
}

Policy* WorldBase::getPolicy(int id)
{
	auto findIt = policies_.find(id);
	if (findIt == policies_.end())
		return nullptr;
	return findIt->second;
}

std::vector<PhantomAgent> WorldBase::getNeighboursOfAgent(int agent_id, float search_radius) const
{
	return getNeighbours(agents_[agent_id]->getPosition(), search_radius, agents_[agent_id]);
}

std::vector<const Agent*> WorldBase::getNeighboursFlat(const Vector2D& position, float search_radius, const Agent* queryingAgent) const
{
	// get the IDs of neighbors
	const auto& agentIDs = agentKDTree->FindAllAgentsInRange(position, search_radius, queryingAgent);

	// convert them to agent pointers
	std::vector<const Agent*> result;
	for (const auto& ID : agentIDs)
		result.push_back(getAgent_const(ID));

	return result;
}

// Find the nearest neighbor of an agent within a radius
const Agent* WorldBase::findNearestNeighborWithinRadius(const Vector2D& position, float search_radius, const Agent* queryingAgent) const
{
	// get the ID of the nearest neighbor
	const auto& agentIDs = agentKDTree->FindKNearestAgents(position, 1, queryingAgent);

	if (agentIDs.empty())
		return nullptr;

	// the list should contain 1 result; convert that ID to an agent pointer
	return getAgent_const(agentIDs[0]);
}

void WorldBase::doStep()
{
	// Before the simulation frame begins, add agents that need to be added now
	while (!agentsToAdd.empty() && agentsToAdd.top().second <= time_)
	{
		addAgentToList(agentsToAdd.top().first);
		agentsToAdd.pop();
	}
	
	// --- Main simulation tasks:
	// 1. build the KD tree for nearest-neighbor computations
	if (agentKDTree != nullptr)
		delete agentKDTree;
	agentKDTree = new AgentKDTree(agents_);

	// 2. compute nearest neighbors for each agent
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); ++i)
		agents_[i]->ComputeNeighbors(this);

	// 3. compute a preferred velocity for each agent
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); ++i)
		agents_[i]->ComputePreferredVelocity();

	// 4. perform local navigation for each agent, to compute a new velocity for them
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); ++i)
		agents_[i]->ComputeNextVelocity(this);

	// 5. compute contact forces for all agents
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); ++i)
		agents_[i]->ComputeContactForces(this);

	// 6. move all agents to their new positions
	updateAllAgents();
	
	// --- End of main simulation tasks.

	// increase the time that has passed
	time_ += delta_time_;

	// remove agents who have reached their goal
	for (int i = (int)agents_.size()-1; i >= 0; --i)
		if (agents_[i]->getRemoveAtGoal() && agents_[i]->hasReachedGoal())
			removeAgentAtListIndex(i);
}

void WorldBase::updateAllAgents()
{
#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); i++)
		agents_[i]->UpdateVelocityAndPosition(delta_time_);
}

std::vector<Agent*> WorldBase::getAgents() 
{
	return agents_;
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

void WorldBase::addAgentToList(Agent* agent)
{
	// add the agent to the list, and store where in the list it is located
	agentPositionsInVector[agent->getID()] = agents_.size();
	agents_.push_back(agent);
}

Agent* WorldBase::addAgent(const Vector2D& position, const Agent::Settings& settings, size_t desiredID, float startTime)
{
	// determine the right ID for the agent
	size_t agentID;
	if (desiredID != std::numeric_limits<size_t>::max() && getAgent(desiredID) == nullptr) // custom ID specified by the user; use it only if it's not already taken
		agentID = desiredID;
	else // determine a good ID automatically
		agentID = nextUnusedAgentID;

	// create the agent and set its position
	Agent* agent = new Agent(agentID, settings);
	agent->setPosition(position);

	// if the new ID is the highest one so far, update the next available ID
	if (agentID >= nextUnusedAgentID)
		nextUnusedAgentID = agentID + 1;

	// if desired, add the agent immediately
	if (startTime <= time_)
		addAgentToList(agent);

	// otherwise, schedule the agent for insertion at a later time
	else
		agentsToAdd.push({ agent, startTime });

	return agent;
}

bool WorldBase::removeAgent(int id)
{
	// find out if the agent with this ID exists
	auto positionInList = agentPositionsInVector.find(id);
	if (positionInList == agentPositionsInVector.end())
		return false;

	removeAgentAtListIndex(positionInList->second);
	return true;
}

void WorldBase::removeAgentAtListIndex(size_t index)
{
	const auto removedAgentID = agents_[index]->getID();
	
	// if the agent is at the end of the list, simply remove it
	if (index + 1 == agents_.size())
	{
		agents_.pop_back();
		agentPositionsInVector.erase(removedAgentID);
	}
	
	// if the agent is not at the end of the list, do some extra management
	else
	{
		// delete the requested agent
		delete agents_[index];

		// move the last agent in the list to the position that has now become free
		auto lastAgent = agents_.back();
		agents_[index] = lastAgent;
		agents_.pop_back();

		// update the position map:
		// - the requested agent is now gone
		agentPositionsInVector.erase(removedAgentID);
		// - another agent has moved
		agentPositionsInVector[lastAgent->getID()] = index;
	}
}

Agent* WorldBase::getAgent(size_t id)
{
	// find out if the agent with this ID exists
	auto positionInList = agentPositionsInVector.find(id);
	if (positionInList == agentPositionsInVector.end())
		return nullptr;
	
	// return the agent who's at the correct position in the list
	return agents_[positionInList->second];
}

const Agent* WorldBase::getAgent_const(size_t id) const
{
	// find out if the agent with this ID exists
	auto positionInList = agentPositionsInVector.find(id);
	if (positionInList == agentPositionsInVector.end())
		return nullptr;

	// return the agent who's at the correct position in the list
	return agents_[positionInList->second];
}

int WorldBase::getNumAgents()
{
	return (int)agents_.size();
}

WorldType WorldBase::getType()
{
	return type_;
}

WorldBase::~WorldBase()
{
	// delete the KD tree
	if (agentKDTree != nullptr)
		delete agentKDTree;

	// delete all agents
	for (Agent* agent : agents_)
		delete agent;
	agents_.clear();

	// delete all agents that were scheduled for insertion
	while (!agentsToAdd.empty())
	{
		delete agentsToAdd.top().first;
		agentsToAdd.pop();
	}

	// delete the mapping from IDs to agents
	agentPositionsInVector.clear();
	nextUnusedAgentID = 0;

	// delete all policies
	for (auto& policy : policies_)
		delete policy.second;
	policies_.clear();
}