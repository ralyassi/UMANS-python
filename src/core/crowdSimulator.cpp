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

#include "core/crowdSimulator.h"
#include "core/world.h"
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
