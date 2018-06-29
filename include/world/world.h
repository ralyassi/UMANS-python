#ifndef LIB_WORLD_H
#define LIB_WORLD_H

#include <tools/vector2D.h>
#include <c++/vector>
#include <agent/agent.h>
#include <obstacle/obstacle.h>

class World
{
  private:
    std::vector<Agent*> agents_;
    std::vector<Obstacle*> obstacles_;

  public :
    World();

    /**
     * Computes a simple neighbourhood of an agent
     * @param agent_id
     * @returns a vector containing the agents located in the neighbourhood
     */
    std::vector<Agent*> get_neighbours_of_agent(int agent_id);
    /**
     * Computes each agent's new velocity
     * @param dt
     */
    void update_all_agents(double dt);

    /**
     * Updates each agent's position according to their wanted new velocity,
     * managing eventual collisions
     */
    void do_step();
};
extern World world01;

#endif //LIB_WORLD_H
