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
