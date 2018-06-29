#ifndef LIB_CROWD_SIMULATOR_H
#define LIB_CROWD_SIMULATOR_H


#include <world/world.h>

class CrowdSimulator {
  private:
    World* world_;

  public:
    /**
     * Loads the world from a configuration file
     */
    void loadInitFile();

    /**
     * Writes the result of the simulation to disk
     */
    void writeSimulation();

    /**
     * Runs one simulation step
     * @param dt
     */
    void stepWorld(int dt);

    /**
     * Runs the simulation for the specified number of steps
     * @param steps
     */
    void runWorld(int steps);

};


#endif //LIB_CROWD_SIMULATOR_H
