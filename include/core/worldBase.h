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

/*
* Types of world allowed.
*/
enum WorldType { BASE, INFINITE, TORIC };
WorldType StringToWorldType(std::string type);
/*
* Define phantom agents. Neighbor queries should return instances of this struct.
*/
struct PhantomAgent {
	Vector2D position; 
	Vector2D velocity;
	const Agent * realAgent; //reference to the corresponding agent (if any)
	PhantomAgent(Vector2D pos, Vector2D vel, const Agent * agent = nullptr) : position(pos), velocity(vel), realAgent(agent){}
	PhantomAgent() {}
};
/**
 * Contains the state of the world (agents and obstacles).
 * Defines the scenario (Infinite, toroidal, etc).
 * Updates agent position and manages collisions.
 */
class WorldBase
{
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

  protected:
	 
	/// The type of this world, e.g. infinite or toroidal.
	const WorldType type_;

	/// A list containing all agents that are currently in the crowd.
	std::vector<Agent*> agents_;
	/// A mapping from agent IDs to positions in the agents_ list.
	/// Because agents can be removed during the simulation, the ID of an agent is not necessarily the same 
	/// as its position in the list. This is why we need this extra administration.
	/// (We could also put all agents directly in a map, but then we could not loop over the agents in parallel with OpenMP.)
	std::map<size_t, size_t> agentPositionsInVector;
	/// The agent ID that will be used for the next agent that gets added.
	size_t nextUnusedAgentID;

	std::vector<std::unique_ptr<Obstacle> > obstacles_;

	/// A list containing all navigation policies, ordered by ID.
	/// Each agent uses one of these policies for its navigation.
	std::map<int, Policy*> policies_;

	int iterations_;
	float delta_time_;
    float time_;
	
	AgentKDTree* agentKDTree;

   /**
   * Finds the nearest neighbor of an agent
   * @param position the center of the neighborhood search
   * @param search_radius
   * @param queryingAgent (optional) a pointer to the agent performing the query
   * @returns a pointer to the nearest neighbor of the agent, or a null pointer if none exists
   */
	const Agent* findNearestNeighborWithinRadius(const Vector2D& position, float search_radius, const Agent* queryingAgent) const;
	
	/*
	* Neighbor search for an infinite flat world (helper for other neighbor search functions).
	*/
	std::vector<const Agent*> getNeighboursFlat(const Vector2D& position, float search_radius, const Agent* queryingAgent) const;

    WorldBase(WorldType type);

public:
	void setNumberOfThreads(int nrThreads);

	void addPolicy(int id, Policy* policy);
	Policy* getPolicy(int id);

    /**
     * Computes a simple neighbourhood of an agent
     * @param agent_id
     * @returns a vector containing the agents located in the neighbourhood
     */
    std::vector<PhantomAgent> getNeighboursOfAgent(int agent_id, float search_radius) const;

	/*
	* Virtual function. Every world does a different neighbor search.
	*/
	virtual std::vector<PhantomAgent> getNeighbours(Vector2D position, float search_radius, const Agent* queryingAgent) const = 0;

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
	inline WorldType getType() { return type_; }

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

	/*******Nanoflann interface********/
	// Must return the number of data agents
	inline size_t kdtree_get_point_count() const { return agents_.size(); }

	// Returns the dim'th component of the idx'th point in the class:
	// Since this is inlined and the "dim" argument is typically an immediate value, the
	//  "if/else's" are actually solved at compile time.
	inline float kdtree_get_pt(const size_t idx, const size_t dim) const
	{
		if (dim == 0) return agents_[idx]->getPosition().x();
		else return agents_[idx]->getPosition().y();
	}

	// Optional bounding-box computation: return false to default to a standard bbox computation loop.
	//   Return true if the BBOX was already computed by the class and returned in "bb" so it can be avoided to redo it again.
	//   Look at bb.size() to find out the expected dimensionality (e.g. 2 or 3 for point clouds)
	template <class BBOX>
	bool kdtree_get_bbox(BBOX& /* bb */) const { return false; }
	/*******End Nanoflann interface********/
};

#endif //LIB_WORLD_BASE_H
