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

#include <core/crowdSimulator.h>
#include "tools/xmlparser.h"
#include "tools/csvwriter.h"

CrowdSimulator::CrowdSimulator()
{
    createNewWorld();
    writer = new CSVWriter();
}

void CrowdSimulator::loadInitFile(const std::string &filename)
{
    XMLParser parser;
    parser.loadMasterConfig(filename, world_.get());
	//world_->setAgents(parser.agents);
    //world_->setObstacles(parser.obstacles);
}

void CrowdSimulator::runConfigFile(const std::string &filename)
{
    XMLParser parser;
    parser.loadMasterConfig(filename, world_.get());
    //world_->setAgents(parser.agents);
    //world_->setObstacles(parser.obstacles);
    runWorld(world_->getIterations(), world_->getDeltaTime());
}




void CrowdSimulator::setOutputDir(const std::string &dirname)
{    
    writer->setDirectory(dirname);
}

void CrowdSimulator::AppendPosInOutput(std::ofstream &outfile, double time, Agent* agent)
{
    if(outfile.is_open())
    {
        outfile << time << "," << agent->getPosition().x() << "," << agent->getPosition().y() << std::endl;
    }  

}

//void CrowdSimulator::addAgentToSimulation(Agent * agent) {
    //world_->AddAgent(agent);
//}
Agent* CrowdSimulator::createAgent() {
	return world_->createAgent();
}

/**
* Runs one simulation step
* @param dt
*/
void CrowdSimulator::stepWorld(float dt)
{
    world_->doStep(dt);
    float t = world_->getTime();
    std::vector<Agent*> agents = world_->getAgents();
    std::map<int, Vector2D> poss;
    for(int i=0; i<agents.size(); i++)
        poss[agents[i]->getID()] = agents[i]->getPosition();
    writer->appendPedPositions(poss, t);
    writer->flush(); //! @todo: should be removed after test
}

/**
* Runs the simulation for the specified number of steps
* @param steps
*/
void CrowdSimulator::runWorld(int steps, float dt) {
    for (int i = 0; i < steps; ++i) {
        stepWorld(dt);
    }
}

void CrowdSimulator::createNewWorld(/*Type of world*/) {
    world_ = std::make_unique<World>();
}
