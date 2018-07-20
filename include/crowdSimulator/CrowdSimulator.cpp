#include "CrowdSimulator.h"
#include "world/world.h"
#include "tools/xmlparser.h"

CrowdSimulator::CrowdSimulator()
{
    world_ = new World;
}

CrowdSimulator::~CrowdSimulator()
{
    delete world_;
}

void CrowdSimulator::loadInitFile(const std::string &filename)
{
    XMLParser parser;
    parser.load(filename);
    world_->setAgents(parser.agents);
    world_->setObstacles(parser.obstacles);
}

void CrowdSimulator::writeSimulation(const std::string &filename)
{

}

void CrowdSimulator::stepWorld(int dt)
{

}

void CrowdSimulator::runWorld(int steps)
{

}
