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

#ifndef LIB_CROWD_SIMULATOR_H
#define LIB_CROWD_SIMULATOR_H

#include <memory>
#include <core/world.h>
#include <core/agent.h>
#include <fstream>
class CSVWriter;

class CrowdSimulator {
 private:

  std::unique_ptr<World> world_;
  CSVWriter* writer;

public:

     CrowdSimulator();

  /**
   * Loads the world from a configuration file
   */
  void loadInitFile(const std::string& filename);

  /**
  * Loads the world from a configuration file
  * and runs the simulation
  */
  void runConfigFile(const std::string &filename);

  /**
  * Load a file with the path to multiple 
   * configuration files and runs the simulation
  */
  void runMasterConfigFile(const std::string &filename);

  /**
   * Writes the result of the simulation to disk
   */
  void setOutputDir(const std::string& dirname);

  /**
   * Runs one simulation step
   * @param dt
   * @todo: keep all the results inside this class, to be written later
   *        or write thme instantly (super time-consuming)
   */
  void stepWorld(float dt);

  /**
   * Runs the simulation for the specified number of steps
   * @param steps
   */
  void runWorld(int steps, float dt);

  void AppendPosInOutput(std::ofstream &outfile, double time, Agent* agent);

  //void addAgentToSimulation(Agent * agent);
  Agent* createAgent();

  void createNewWorld(/*Type of world*/);

  World * getWorld() { return world_.get(); }

};

#endif
