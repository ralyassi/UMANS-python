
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
  @file		xmlparser.cpp
  @class	XMLParser
  @date    	22/6/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================
#include "tinyxml2.h"
#include "tools/xmlparser.h"
#include "core/agent.h"
#include "core/obstacle.h"
#include "CostFunctions/goalReaching.h"
#include "CostFunctions/socialforces.h"


XMLParser::XMLParser()
{

}

void XMLParser::save(const std::string &filename)
{
}

void XMLParser::load(const std::string &filename)
{
  agents.clear();
  obstacles.clear();


  // Parse the XML into the property tree.
// If the path cannot be resolved, an exception is thrown.
  tinyxml2::XMLDocument doc;
  doc.LoadFile(filename.data());
  if (doc.ErrorID()!= 0)
  {
    std::cerr << "Could not parse XML file!" << std::endl;
    return;
  }

  tinyxml2::XMLHandle docHandle(&doc);
  tinyxml2::XMLHandle agentHandle = docHandle.FirstChildElement("World").FirstChildElement("Agents").FirstChildElement("Agent");
  if (!agentHandle.ToElement()) {
    std::cerr << "Could not find any Agent in the XML file!" << std::endl;
    return;
  }

  int agentIndex = 0;
  tinyxml2::XMLElement* agentElement = agentHandle.ToElement();
  do
  {
    Agent *agent_data = new Agent();

    //id and radius
    int id;
    float radius;
    agentElement->QueryIntAttribute("id", &id);
    agentElement->QueryFloatAttribute("rad", &radius);
    agent_data->setID(id);
    agent_data->setRadius(radius);

    //position
    tinyxml2::XMLElement* positionElement = agentElement->FirstChildElement("pos");
    if (!positionElement) {
      std::cerr << "Agent " << agentIndex << " needs a position element"<< std::endl;
      return;
    }
    float x, y;
    positionElement->QueryFloatAttribute("x", &x);
    positionElement->QueryFloatAttribute("y", &y);
    agent_data->setPosition(x, y);



    //goal
    tinyxml2::XMLElement* goalElement = agentElement->FirstChildElement("goal");
    if (!goalElement) {
      std::cerr << "Agent " << agentIndex << " needs a goal element" << std::endl;
      return;
    }
    goalElement->QueryFloatAttribute("x", &x);
    goalElement->QueryFloatAttribute("y", &y);
    agent_data->setGoal(x, y);


    //policy
    tinyxml2::XMLElement* policyElement = agentElement->FirstChildElement("policy");
    if (!policyElement) {
      std::cerr << "Agent " << agentIndex << " needs a policy element" << std::endl;
      return;
    }
    tinyxml2::XMLElement* functionsElement = policyElement->FirstChildElement("functions");
    if (!functionsElement) {
      std::cerr << "Agent " << agentIndex;
      std::cerr << " needs a policy functions element" << std::endl;
      return;
    }

    tinyxml2::XMLElement* funcElement = functionsElement->FirstChildElement();
    if (!funcElement) {
      std::cerr << "Agent " << agentIndex;
      std::cerr << " needs at least one cost function element" << std::endl;
      return;
    }

    Policy* pl = new Policy;
    do
    {
      
      std::string costFunctionName;
      costFunctionName = funcElement->Attribute("name");
      float coeff;
      funcElement->QueryFloatAttribute("coeff", &coeff);
      if (costFunctionName == SocialForces().getName()) 
      {
        pl->addCostFunction(new SocialForces, coeff);
      }
      else if (costFunctionName == GoalReaching().getName()) 
      {
        pl->addCostFunction(new GoalReaching, coeff);
      }
      else {
      }

    } while ((funcElement = funcElement->NextSiblingElement()) != NULL);

    agent_data->setPolicy(pl);



    agents.push_back(agent_data);
    ++agentIndex;
  } while ((agentElement = agentElement->NextSiblingElement())!=NULL);



}



/*
#include "tools/xmlparser.h"
#include "core/agent.h"
#include "core/obstacle.h"
#include "CostFunctions/goalReaching.h"
#include "CostFunctions/socialforces.h"

namespace pt = boost::property_tree;

XMLParser::XMLParser()
{

}

void XMLParser::load(const std::string &filename)
{
    // Create empty property tree object
    pt::ptree tree;
    agents.clear();
    obstacles.clear();

    // Parse the XML into the property tree.
    // If the path cannot be resolved, an exception is thrown.
    try {
        pt::read_xml(filename, tree);
    }
    catch(...) {
        std::cerr << "Could not parse XML file!" << std::endl;
        return;
    }
    try {
        // Use get_child to find the node containing the modules, and iterate over
        // its children. If the path cannot be resolved, get_child throws.
        // A C++11 for-range loop would also work.
        const pt::ptree & agent_nodes = tree.get_child("World.Agents");
        BOOST_FOREACH(const pt::ptree::value_type & agent_node, agent_nodes)
        {
            Agent *agent_data = new Agent();
            agent_data->setID(agent_node.second.get_child("<xmlattr>").get<int>("id"));
            agent_data->setRadius(agent_node.second.get_child("<xmlattr>").get<float>("rad"));

            const pt::ptree & pos_node = agent_node.second.get_child("pos");
            agent_data->setPosition(pos_node.get<float>("<xmlattr>.x"), pos_node.get<float>("<xmlattr>.y"));

            const pt::ptree & goal_node = agent_node.second.get_child("goal");
            agent_data->setGoal(goal_node.get<float>("<xmlattr>.x"), goal_node.get<float>("<xmlattr>.y"));

            /// Read policies
            const pt::ptree & cost_nodes = agent_node.second.get_child("policy.functions");
            Policy* pl = new Policy;
            //if(policy_node.get)
            BOOST_FOREACH(const pt::ptree::value_type & cost_node, cost_nodes)
            {
                std::string cost_func_name = cost_node.second.get_child("<xmlattr>").get<std::string>("name");
                float coeff = cost_node.second.get_child("<xmlattr>").get<float>("coeff");
                if(cost_func_name == SocialForces().getName())
                    pl->addCostFunction(new SocialForces, coeff);
                else if(cost_func_name == GoalReaching().getName())
                    pl->addCostFunction(new GoalReaching, coeff);
                else { }
            }
            agent_data->setPolicy(pl);

//            std::string goal_type_str = goal_node.get<std::string>("<xmlattr>.type");
//            if(goal_type_str.compare("dir") == 0)
//                agent_data->setGoalType(Agent::eGoalDir);
//            else //if(goal_type_str.compare("loc") == 0)
//                agent_data->setGoalType(Agent::eGoalLoc);
            agents.push_back(agent_data);
        }
    } catch(...) {
        std::cerr << "Could not find any Agent in the XML file!" << std::endl;
        return;
    }

    try {
        const pt::ptree & obstacle_nodes = tree.get_child("World.Obstacles");
        BOOST_FOREACH(const pt::ptree::value_type & obstacle_node, obstacle_nodes)
        {
            Obstacle* obstacle_data = new Obstacle;
            BOOST_FOREACH(const pt::ptree::value_type & vertex_node, obstacle_node.second)
            {
                Vector2D vertex;
                vertex.setX(vertex_node.second.get<float>("<xmlattr>.x"));
                vertex.setY(vertex_node.second.get<float>("<xmlattr>.y"));
                obstacle_data->appendVertex(vertex);
            }
            obstacles.push_back(obstacle_data);
        }
    }
    catch(...) {
        std::cout << "Could not find any Obstacle from XML file!" << std::endl;
    }

    // Use the default-value version of get to find the debug level.
}

void XMLParser::save(const std::string &filename)
{
    pt::ptree tree;
    try {
        for(size_t i=0; i<obstacles.size(); i++)
        {
            pt::ptree &obs_node = tree.add("World.Obstacles.Obstacle", "");
            for(size_t j=0; j<obstacles[i]->numOfVertices(); j++)
            {
                pt::ptree &vertex_node = obs_node.add("vertex", "");
                obstacles[i]->vertices();
                vertex_node.put("<xmlattr>.x", obstacles[i]->vertex(j).x());
                vertex_node.put("<xmlattr>.y", obstacles[i]->vertex(j).y());
            }
        }

        for(size_t i=0; i<agents.size(); i++)
        {
            pt::ptree &agent_node = tree.add("World.Agents.Agent", "");
            agent_node.put("<xmlattr>.id", agents[i]->getID());
            agent_node.put("<xmlattr>.rad", agents[i]->getRadius());
            agent_node.put("pos.<xmlattr>.x", agents[i]->getPosition().x());
            agent_node.put("pos.<xmlattr>.y", agents[i]->getPosition().y());
            agent_node.put("goal.<xmlattr>.x", agents[i]->getGoal().x());
            agent_node.put("goal.<xmlattr>.y", agents[i]->getGoal().y());           

            Policy* policy = agents[i]->getPolicy();
            if(policy != NULL)
            {
                for(size_t j=0; j<policy->getCostFunctionCount(); j++) {
                    pt::ptree &cost_node = agent_node.add("policy.functions.Cost", "");
                    cost_node.put("<xmlattr>.name", policy->getCostFunctions()[j]->getName());
                    cost_node.put("<xmlattr>.coeff", policy->getParameters()[j]);
                }
            }
        }

        pt::write_xml(filename, tree);
    } catch(...) {
        std::cerr << "Some problem occured during writing XML file!" << std::endl;
    }
}
*/