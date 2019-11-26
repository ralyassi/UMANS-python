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

#ifndef LIB_CROWD_SIMULATOR_H
#define LIB_CROWD_SIMULATOR_H

#include <memory>
#include <core/worldBase.h>
#include <core/agent.h>
#include <fstream>
class CSVWriter;

class CrowdSimulator {
 private:

  std::unique_ptr<WorldBase> world_;
  CSVWriter* writer;
  bool isConsoleApplication_;

public:

     CrowdSimulator(bool isConsoleApplication = true);
	 ~CrowdSimulator();

  /**
   * Loads the world from a configuration file
   */
  void loadConfigFile(const std::string& filename);

  /**
   * Loads the world from a "master" configuration file
   * that can contain references to other configuration files
   */
  void loadMasterConfigFile(const std::string& filename);

  /**
   * Loads the world from a configuration file
   * and then runs the simulation
   */
  void runConfigFile(const std::string &filename);

  /**
   * Loads the world from a "master" configuration file
   * that can contain references to other configuration files, 
   * and then runs the simulation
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
  void stepWorld();

  /**
   * Runs the simulation for the specified number of steps
   * @param steps
   */
  void runWorld(int steps);

  void AppendPosInOutput(std::ofstream &outfile, double time, Agent* agent);

  //void addAgentToSimulation(Agent * agent);
  Agent* createAgent();

  void createNewWorld(WorldType type);

  WorldBase * getWorld() { return world_.get(); }

};

#endif
