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

/// <summary>Wrapper object that manages the overall crowd simulation.</summary>
class CrowdSimulator
{
private:

  std::unique_ptr<WorldBase> world_;
  CSVWriter* writer_;
  bool isConsoleApplication_;
  int nrIterations_;

public:

  /// <summary>Creates a new CrowdSimulator object by loading a given configuration file.</summary>
  /// <remarks>Note: The caller of this method is responsible for deleting the resulting CrowdSimulator object.</remarks>
  /// <param name="filename">The name of the configuration file to load.</param>
  /// <param name="isConsoleApplication">Whether or not the simulation will run inside a console application. 
  /// This affects whether or not the program will try to print progress information to the console.</param>
  /// <returns>A pointer to new CrowdSimulator object, or nullptr if the loading failed for any reason.</returns>
  static CrowdSimulator* FromConfigFile(const std::string& filename, bool isConsoleApplication);

  /// <summary>Destroys this CrowdSimulator object.</summary>
  ~CrowdSimulator();

  /// <summary>Prepares this CrowdSimulator for writing simulation output (as CSV files) to the given directory.</summary>
  /// <param name="dirname">The name of the directory to use for output.</param>
  void SetCSVOutputDirectory(const std::string& dirname);

  /// <summary>Runs the given number of simulation steps.</summary>
  /// <param name="nrSteps">The number of simulation steps to run; should be at least 1, otherwise nothing happens.</param>
  void RunSimulationSteps(int nrSteps=1);

  /// <summary>Runs the crowd simulation for the number of iterations specified in the previously loaded config file.</summary>
  /// <remarks>If the config file does not specify a number of iterations, then this method will do nothing.</remarks>
  void RunSimulationUntilEnd();
  
  /// <summary>Returns a pointer to the world in which the simulation takes place.</summary>
  WorldBase* getWorld() { return world_.get(); }

private:
	CrowdSimulator(bool isConsoleApplication);

	bool FromConfigFile_loadWorld(const tinyxml2::XMLElement* worldElement);
	bool FromConfigFile_loadPolicy(const tinyxml2::XMLElement* policyElement);
	bool FromConfigFile_loadAgent(const tinyxml2::XMLElement* policyElement);
};

#endif
