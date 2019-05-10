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

#include <vector>
#include <iostream>
#include "core/crowdSimulator.h"
#include <CostFunctions/goalReaching.h>
#include <CostFunctions/socialforces.h>
#include <CostFunctions/directionalGoalReaching.h>
#include <iostream>
#include <fstream>

using namespace std;

int main( int argc, char * argv[] )
{
    CrowdSimulator cs;
	char * output = "./output/";
//	char * masterConfigFile = "./MainConfig.xml";
	char * masterConfigFile = "C:/Users/abonneau/Stage/OCSR/OCSR/release/MainConfig.xml";
	if (argc ==2) {
		if (argv[1] == "-c" || argv[1] == "-h" || argv[1] == "-help") {
			std::cout <<  " The optional arguments are :  " << std::endl;
			std::cout << argv[0] << " outputDirectory" << std::endl;
			std::cout << argv[0] <<" outputDirectory  mainConfigDirectory/MainConfig.xml " << std::endl;
			std::cout << argv[0] << " -c  mainConfigDirectory/MainConfig.xml " << std::endl;
			return -1;
		}
		else {
			output = argv[1];
		}
	}

	if (argc == 3) {
		if (argv[1] != "-c") {
			output = argv[1];
		}
		masterConfigFile = argv[2];

	}
    cs.setOutputDir(output);
    cs.runMasterConfigFile(masterConfigFile);
	//cs.runWorld(1000, 0.0333);

  std::cout << "Simulation done"<< std::endl;


  std::cout << "---------------" << std::endl;



//  for(int i = 0; i < MAX_AGENTS; i++){
//    agents.push_back(new Agent());
//  }

  //agents[20]->printPosition();
}
