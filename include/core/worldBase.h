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
#ifndef LIB_WORLD_BASE_H
#define LIB_WORLD_BASE_H

#include <vector>
#include <memory>
#include <string>
#include <queue>

#include "core/agent.h"
#include "core/obstacle.h"

#include "core/AgentKDTree.h"

/// <summary>A reference to an agent in the simulation, possibly with a transposed position.
/// Nearest-neighbor queries in WorldBase return results of this type.</summary>
struct PhantomAgent
{
	/// <summary>The agent's position, possibly transposed to match the type of world in which the simulation takes place.</summary>
	Vector2D position; 
	
	/// <summary>The agent's velocity, possibly transposed to match the type of world in which the simulation takes place.</summary>
	Vector2D velocity;

	/// <summary>A pointer to the original Agent in the simulation.</summary>
	const Agent* realAgent;

	/// <summary>Creates a PhantomAgent with the given details.</summary>
	/// <param name="pos">The position of the PhantomAgent.</param>
	/// <param name="vel">The velocity of the PhantomAgent.</param>
	/// <param name="agent">A pointer to the original Agent in the simulation.</param>
	PhantomAgent(const Vector2D& pos, const Vector2D& vel, const Agent* agent) 
		: position(pos), velocity(vel), realAgent(agent){}

	PhantomAgent() : realAgent(nullptr) {}
};

/// <summary>An abstract class describing the world in which the simulation takes place.</summary>
class WorldBase
{
public:
	/// <summary>An enum containing the types of world in which a simulation takes place.</summary>
	enum Type { UNKNOWN, INFINITE, TORIC };
	static Type StringToWorldType(const std::string& type);

private:
	typedef std::pair<Agent*, double> AgentTimePair; 
	struct AgentTimePairComparator
	{
		bool operator()(const AgentTimePair& a, const AgentTimePair& b)
		{
			return a.second > b.second;
		}
	};

	typedef std::priority_queue<AgentTimePair, std::vector<AgentTimePair>, AgentTimePairComparator> AgentQueue;
	
	/// <summary>A list of agents (sorted by time) that will be added to the simulation in the future.</summary>
	AgentQueue agentsToAdd;

	/// <summary>A kd-tree of agent positions, used for nearest-neighbor queries.</summary>
	AgentKDTree* agentKDTree;

	/// <summary>A mapping from agent IDs to positions in the agents_ list.</summary>
	/// <remarks>Because agents can be removed during the simulation, the ID of an agent is not necessarily the same 
	/// as its position in the list. This is why we need this extra administration.
	/// (We could also put all agents directly in a map, but then we could not loop over the agents in parallel with OpenMP.)</remarks>
	std::map<size_t, size_t> agentPositionsInVector;

	/// <summary>The agent ID that will be used for the next agent that gets added.</summary>
	size_t nextUnusedAgentID;

	/// <summary>A list containing all navigation policies, ordered by ID.
	/// Each agent uses one of these policies for its navigation.</summary>
	std::map<int, Policy*> policies_;

protected:
	 
	/// <summary>The type of this world, e.g. infinite or toroidal.</summary>
	const Type type_;

	/// <summary>A list containing all agents that are currently in the crowd.</summary>
	std::vector<Agent*> agents_;

	//std::vector<std::unique_ptr<Obstacle> > obstacles_;

	int iterations_;
	float delta_time_;
    float time_;
	
	/// <summary>Computes and returns a list of all agents that lie within a given radius of a given position.</summary>
	/// <param name="position">A query position.</param>
	/// <param name="search_radius">A query radius.</param>
	/// <param name="queryingAgent">A pointer to the Agent object performing the query. This agent will be excluded from the results.
	/// Use nullptr to not exclude any agents.</param>
	/// <returns>A list of pointers to agents queryingAgent lie within "search_radius" meters of "position", 
	/// excluding the agent denoted by "queryingAgent" (if it exists).</returns>
	std::vector<const Agent*> computeNeighbors_Flat(const Vector2D& position, float search_radius, const Agent* queryingAgent) const;

    WorldBase(Type type);

public:
	void setNumberOfThreads(int nrThreads);

	void addPolicy(int id, Policy* policy);
	Policy* getPolicy(int id);

	/*
	* Virtual function. Every world does a different neighbor search.
	*/
	virtual std::vector<PhantomAgent> ComputeNeighbors(const Vector2D& position, float search_radius, const Agent* queryingAgent) const = 0;

    /**
     * Computes each agent's new velocity and position
     */
    virtual void updateAllAgents();

    /**
     * Updates each agent's position according to their wanted new velocity,
     * managing eventual collisions
     */
    void doStep();

	/*
	* Get agent id.
	*/
	Agent* getAgent(size_t id);
	const Agent* getAgent_const(size_t id) const;
	inline const std::vector<Agent *> getAgents() const { return agents_; }
	inline float getTime() const { return time_; }
	inline float getDeltaTime() const { return delta_time_; }
	inline Type getType() { return type_; }

    void setDeltaTime(float delta_time);

	/// Creates a new Agent object to be added to the simulation at the given time.
	/// If the given time has already been reached, the agent will be added to the simulation immediately. 
	/// Otherwise, the agent will be scheduled for insertion at the given moment.
	Agent* addAgent(const Vector2D& position, const Agent::Settings& settings, size_t desiredID = std::numeric_limits<size_t>::max(), float startTime = 0);

	/// Tries to remove the agent with the given ID from the simulation.
	bool removeAgent(int id);

	virtual ~WorldBase();

  private:
	/// Adds a (previously created) agent to the simulation.
	void addAgentToList(Agent* agent);
	  
	/// Removes the agent at a given position in the list, 
	/// and does the necessary management to keep this list valid.
	void removeAgentAtListIndex(size_t index);
};

#endif //LIB_WORLD_BASE_H
