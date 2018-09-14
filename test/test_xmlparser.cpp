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

//========================================================================
/*!
  @file		xmlparsertest.cpp
  @class	XMLParserTest
  @date    	29/6/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#ifndef _XMLPARSER_TEST_H
#define _XMLPARSER_TEST_H

#include <math.h>
#include <assert.h>
#include <boost/timer.hpp>

#include "../include/tools/xmlparser.h"
#include "../include/core/agent.h"
#include "../include/core/obstacle.h"
#include "../include/CostFunctions/goalReaching.h"
#include "../include/CostFunctions/socialforces.h"

int main(int argc, char * argv[])
{
    std::string filename = "test2.xml";
    XMLParser xml_parser_write;
    XMLParser xml_parser_read;
    float eps = 10E-8;

    size_t Nped = 1;
    for(size_t i=0; i<Nped; i++)
    {
        Agent *agent_i = new Agent;
        agent_i->setID(i);
        agent_i->setRadius(0.25);
        agent_i->setPosition((rand()%100)/10., (rand()%100)/10.);
        agent_i->setGoal(-(rand()%100)/10., -(rand()%100)/10.);
        Policy * pl = new Policy;
        pl->addCostFunction(new SocialForces(), 0.4);
        pl->addCostFunction(new SocialForces(), 0.6);
        agent_i->setPolicy(pl);
        //agent_i->setGoalType((rand()%2)? Agent::eGoalLoc : Agent::eGoalDir);
        xml_parser_write.agents.push_back(agent_i);
    }

    size_t Nobs = 1;
    for(size_t i=0; i<Nobs; i++)
    {
        Obstacle *obs_i = new Obstacle;
        Vector2D p1(rand()%100,rand()%100);
        Vector2D p2(rand()%100,rand()%100);
        obs_i->appendVertex(p1);
        obs_i->appendVertex(p2);
        xml_parser_write.obstacles.push_back(obs_i);
    }
    xml_parser_write.save(filename);


    xml_parser_read.load(filename);

    assert(xml_parser_read.agents.size() == Nped);
    assert(xml_parser_read.obstacles.size() == Nobs);

    for(size_t i=0; i<Nped; i++)
    {
        assert(fabs(xml_parser_read.agents[i]->getPosition().x() - xml_parser_write.agents[i]->getPosition().x()) < eps);
        assert(fabs(xml_parser_read.agents[i]->getPosition().y() - xml_parser_write.agents[i]->getPosition().y()) < eps);
        assert(fabs(xml_parser_read.agents[i]->getGoal().x() - xml_parser_write.agents[i]->getGoal().x()) < eps);
        assert(fabs(xml_parser_read.agents[i]->getGoal().y() - xml_parser_write.agents[i]->getGoal().y()) < eps);
        //assert(xml_parser_read.agents[i]->getGoalType() == xml_parser_write.agents[i]->getGoalType());
    }

    for(size_t i=0; i<Nobs; i++)
    {
        assert(fabs(xml_parser_read.obstacles[i]->vertex(0).x() - xml_parser_write.obstacles[i]->vertex(0).x()) < eps);
        assert(fabs(xml_parser_read.obstacles[i]->vertex(0).y() - xml_parser_write.obstacles[i]->vertex(0).y()) < eps);
        assert(fabs(xml_parser_read.obstacles[i]->vertex(1).x() - xml_parser_write.obstacles[i]->vertex(1).x()) < eps);
        assert(fabs(xml_parser_read.obstacles[i]->vertex(1).y() - xml_parser_write.obstacles[i]->vertex(1).y()) < eps);
    }

    std::cout << "Testing XML Parser finished successfully" << std::endl;
    for(int i=0; i<xml_parser_read.agents.size(); i++)
        delete xml_parser_read.agents[i];
    for(int i=0; i<xml_parser_read.obstacles.size(); i++)
        delete xml_parser_read.obstacles[i];
    for(int i=0; i<xml_parser_write.agents.size(); i++)
        delete xml_parser_write.agents[i];
    for(int i=0; i<xml_parser_write.obstacles.size(); i++)
        delete xml_parser_write.obstacles[i];
}


#endif // XMLPARSERTEST_H
