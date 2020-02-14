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
**	Alicia Nic�s Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/
#include <core/crowdSimulator.h>

#include <vector>
#include <iostream>
#include <fstream>

using namespace std;

int main( int argc, char * argv[] )
{
	std::cout << argc << std::endl;
	const char * output = "./output/";
	const char * configFile = "./MainConfig.xml";
	
	if (argc == 2)
	{
		if (strcmp("-h", argv[1])==0 || strcmp("-c", argv[1]) == 0 || strcmp("-help", argv[1]) == 0) 
		{
			std::cout <<  " The optional arguments are :  " << std::endl;
			std::cout << argv[0] << " outputDirectory" << std::endl;
			std::cout << argv[0] <<" outputDirectory  mainConfigDirectory/MainConfig.xml " << std::endl;
			std::cout << argv[0] << " -c  mainConfigDirectory/MainConfig.xml " << std::endl;
			return -1;
		}

		else
			output = argv[1];
	}

	else if (argc == 3)
	{
		if (strcmp("-c", argv[1]) != 0)
			output = argv[1];
		configFile = argv[2];
	}

	
	CrowdSimulator* cs = CrowdSimulator::FromConfigFile(configFile, true);
    cs->SetCSVOutputDirectory(output);
	cs->RunSimulationUntilEnd();

	std::cout << "Simulation done" << std::endl;

	delete cs;

	std::cout << "---------------" << std::endl;

}
