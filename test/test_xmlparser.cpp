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
#include <memory>

#include "../include/tools/xmlparser.h"
#include "../include/core/crowdSimulator.h"

#include "../include/core/agent.h"
#include "../include/core/obstacle.h"
#include "../include/CostFunctions/goalReaching.h"
#include "../include/CostFunctions/socialforces.h"

int main(int argc, char * argv[])
{
    std::string filename = "test2.xml";
    XMLParser xml_parser;
    float eps = 10E-8;
    
    size_t Nped = 5;
    CrowdSimulator saveCrowdSimulator;
    for(size_t i=0; i<Nped; i++)
    {
      
        Agent *agent_i = saveCrowdSimulator.createAgent();
        agent_i->setRadius(0.25);
        agent_i->setPosition((rand()%100)/10., (rand()%100)/10.);
        agent_i->setGoal(-(rand()%100)/10., -(rand()%100)/10.);
        std::shared_ptr<Policy> policy = std::make_shared<Policy>();
        std::shared_ptr<SocialForces> socialForces = std::make_shared<SocialForces>();
        std::shared_ptr<GoalReaching> goalReaching = std::make_shared<GoalReaching>();

        policy->addCostFunction(socialForces, 0.4);
        policy->addCostFunction(goalReaching, 0.6);
        agent_i->setPolicy(policy);
        //agent_i->setGoalType((rand()%2)? Agent::eGoalLoc : Agent::eGoalDir);
    }
    /*
    size_t Nobs = 0;
    for(size_t i=0; i<Nobs; i++)
    {
        Obstacle *obs_i = new Obstacle;
        Vector2D p1(rand()%100,rand()%100);
        Vector2D p2(rand()%100,rand()%100);
        obs_i->appendVertex(p1);
        obs_i->appendVertex(p2);
        xml_parser_write.obstacles.push_back(obs_i);
    }
    */
    xml_parser.save(filename,saveCrowdSimulator.getWorld());

    CrowdSimulator loadCrowdSimulator;
    xml_parser.load(filename,loadCrowdSimulator.getWorld());

    assert(loadCrowdSimulator.getWorld()->getAgents().size() == Nped);

    for(size_t i=0; i<Nped; i++)
    {
        assert(fabs(loadCrowdSimulator.getWorld()->getAgents()[i]->getPosition().x() - saveCrowdSimulator.getWorld()->getAgents()[i]->getPosition().x()) < eps);
        assert(fabs(loadCrowdSimulator.getWorld()->getAgents()[i]->getPosition().y() - saveCrowdSimulator.getWorld()->getAgents()[i]->getPosition().y()) < eps);
        assert(fabs(loadCrowdSimulator.getWorld()->getAgents()[i]->getGoal().x() - saveCrowdSimulator.getWorld()->getAgents()[i]->getGoal().x()) < eps);
        assert(fabs(loadCrowdSimulator.getWorld()->getAgents()[i]->getGoal().y() - saveCrowdSimulator.getWorld()->getAgents()[i]->getGoal().y()) < eps);
        assert(
            loadCrowdSimulator.getWorld()->getAgents()[i]->
            getPolicy()->getCostFunctions()[0]->getName() == "SocialForces"
        );
        assert(
            loadCrowdSimulator.getWorld()->getAgents()[i]->
            getPolicy()->getCostFunctions()[1]->getName() == "GoalReaching"
        );
        
        //assert(xml_parser_read.agents[i]->getGoalType() == xml_parser_write.agents[i]->getGoalType());
    }



    std::cout << "Testing XML Parser finished successfully" << std::endl;
    
}


#endif // XMLPARSERTEST_H
