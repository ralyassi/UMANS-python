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
#include "tools/xmlparser.h"
#include "tools/csvwriter.h"
#include "core/worldInfinite.h"
#include "core/worldToric.h"
#include "CostFunctions/costFunctionRegistration.h"

CrowdSimulator::CrowdSimulator(bool isConsoleApplication) : isConsoleApplication_(isConsoleApplication)
{
	RegisterCostFunctions();
    //createNewWorld(WorldType::INFINITE);
	writer = nullptr;
}

CrowdSimulator::~CrowdSimulator()
{
	if (writer != nullptr)
		delete writer;
}

bool CrowdSimulator::loadConfigFile(const std::string &filename)
{
    XMLParser parser;
    return parser.loadConfig(filename, this);
}

bool CrowdSimulator::loadMasterConfigFile(const std::string &filename)
{
	XMLParser parser;
	return parser.loadMasterConfig(filename, this);
}

void CrowdSimulator::runConfigFile(const std::string &filename)
{
	loadConfigFile(filename);
	runWorld(world_->getIterations());
}

void CrowdSimulator::runMasterConfigFile(const std::string &filename)
{
	loadMasterConfigFile(filename);
	runWorld(world_->getIterations());
}

void CrowdSimulator::setOutputDir(const std::string &dirname)
{    
	if (writer == nullptr)
		writer = new CSVWriter();
	writer->setDirectory(dirname);
}

void CrowdSimulator::AppendPosInOutput(std::ofstream &outfile, double time, Agent* agent)
{
    if (outfile.is_open())
        outfile << time << "," << agent->getPosition().x() << "," << agent->getPosition().y() << std::endl;
}

//void CrowdSimulator::addAgentToSimulation(Agent * agent) {
    //world_->AddAgent(agent);
//}
Agent* CrowdSimulator::createAgent() {
	return world_->addAgent();
}

/**
* Runs one simulation step
* @param dt
*/
void CrowdSimulator::stepWorld()
{
    world_->doStep();
    
	float t = world_->getTime();
	const std::vector<Agent*>& agents = world_->getAgents();

	if (writer != nullptr)
	{
		std::map<int, Vector2D> poss;
		for (const Agent* agent : agents)
			poss[(int)agent->getID()] = agent->getPosition();

		writer->appendPedPositions(poss, t);
		//writer.flush(); //! @todo: should be removed after test
	}
}

/**
* Runs the simulation for the specified number of steps
* @param steps
*/
void CrowdSimulator::runWorld(int steps)
{
	int p = steps/50;

	if (isConsoleApplication_)
		std::cout << "|--------------------------------------------------|100%" << std::endl << "[";
	for (int i = 0; i < steps; ++i)
	{
        stepWorld();
		if (isConsoleApplication_ && i%p == 0) 
			std::cout << "#" << std::flush;
	}
	
	if (isConsoleApplication_)
		std::cout << "]" << std::endl;

	if (writer != nullptr)
		writer->flush();
}

void CrowdSimulator::createNewWorld(WorldType type) {
	switch (type)
	{
	case WorldType::INFINITE:
		world_ = std::make_unique<WorldInfinite>();
		std::cout << "Created Infinite world" << std::endl;
		break;
	case WorldType::TORIC:
		world_ = std::make_unique<WorldToric>();
		std::cout << "Created Toric world" << std::endl;
		break;
	default:
		std::cerr << "Warning: Invalid world type. Selecting default type (Infinite)" << std::endl; 
		world_ = std::make_unique<WorldInfinite>();
		break;
	}
}
