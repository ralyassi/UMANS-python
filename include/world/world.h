#ifndef LIB_WORLD_H
#define LIB_WORLD_H

#include <vector>
#include "agent/agent.h"
#include "obstacle/Obstacle.h"

#include "tools/vector2D.h"
#include "tools/lq2D.h"

/**
 * Contains the state of the world (agents and obstacles).
 * Defines the scenario (Infinite, toroidal, etc).
 * Updates agent position and manages collisions.
 */
class World
{
  private:
    std::vector<Agent*> agents_;
    std::vector<Obstacle*> obstacles_;

    lqInternalDB2D *lqDB;
    std::vector<lqClientProxy2D*> lqProxies;
    static void perNeighborCallBackFunction  (void* clientObject, float /*distanceSquared*/, void* clientQueryState);

  public :
    World();

    /**
     * Computes a simple neighbourhood of an agent
     * @param agent_id
     * @returns a vector containing the agents located in the neighbourhood
     */
    std::vector<Agent*> getNeighboursOfAgent(int agent_id, float search_radius);
    /**
     * Computes each agent's new velocity
     * @param dt
     */
    void updateAllAgents(double dt);

    /**
     * Updates each agent's position according to their wanted new velocity,
     * managing eventual collisions
     */
    void doStep();
};

#endif //LIB_WORLD_H
