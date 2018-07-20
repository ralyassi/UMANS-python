#ifndef LIB_CROWD_SIMULATOR_H
#define LIB_CROWD_SIMULATOR_H


class World;
#include <string>

class CrowdSimulator
{
 private:
  World* world_;

 public:
  /*
   * Class default constructor
   */
  CrowdSimulator();

  /*
   * Class Destructor
   */
  ~CrowdSimulator();
  /**
   * Loads the world from a configuration file
   */
  void loadInitFile(const std::string &filename);

  /**
   * Writes the result of the simulation to disk
   */
  void writeSimulation(const std::string &filename);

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
