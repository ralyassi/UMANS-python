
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
#include "core/costFunctionFactory.h"
#include <fstream>
#include <map>

XMLParser::XMLParser()
{

}
void XMLParser::load(const std::string &filename, World * world)
{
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


  //start by parsing the policies, because the agents reference them
  tinyxml2::XMLHandle policyHandle = docHandle.FirstChildElement("World").FirstChildElement("Policies").FirstChildElement("Policy");
  if (!policyHandle.ToElement()) {
      std::cerr << "Could not find any Policy nodes in the XML file!" << std::endl;
      return;
  }

  std::map<int, std::shared_ptr<Policy>> IDToPolicyMap;


  int policyIndex = 0;
  tinyxml2::XMLElement* policyElement = policyHandle.ToElement();
  do
  {
      auto pl = std::make_shared<Policy>();

      int policyID;
      policyElement->QueryIntAttribute("id", &policyID);
      IDToPolicyMap[policyID] = pl;


      tinyxml2::XMLElement* funcElement = policyElement->FirstChildElement("costfunction");
      if (!funcElement) {
          std::cerr << "Policy " << policyIndex;
          std::cerr <<  "needs at least one cost function element" << std::endl;
          return;
      }



      do
      {

          std::string costFunctionName;
          costFunctionName = funcElement->Attribute("name");
          float coeff;
          funcElement->QueryFloatAttribute("coeff", &coeff);

          std::shared_ptr<CostFunction> costFunction;
          costFunction =
              CostFunctionFactory().CreateCostFunction(costFunctionName);

          pl->addCostFunction(costFunction, coeff);


      } while ((funcElement = funcElement->NextSiblingElement()) != NULL);

      ++policyIndex;


  } while ((policyElement = policyElement->NextSiblingElement()) != NULL);







  tinyxml2::XMLHandle agentHandle = docHandle.FirstChildElement("World").FirstChildElement("Agents").FirstChildElement("Agent");
  if (!agentHandle.ToElement()) {
    std::cerr << "Could not find any Agent in the XML file!" << std::endl;
    return;
  }




  int agentIndex = 0;
  tinyxml2::XMLElement* agentElement = agentHandle.ToElement();
  do
  {
    Agent *agent_data = world->createAgent();

    //id and radius
    int id;
    float radius;
    agentElement->QueryIntAttribute("id", &id);
    agentElement->QueryFloatAttribute("rad", &radius);
    //agent_data->setID(id); //Automatically set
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
    tinyxml2::XMLElement* policyElement = agentElement->FirstChildElement("Policy");
    if (!policyElement) {
      std::cerr << "Agent " << agentIndex << " needs a policy element" << std::endl;
      return;
    }

    int agentPolicyID;

    policyElement->QueryIntAttribute("id", &agentPolicyID);

    try {
        IDToPolicyMap.at(agentPolicyID);
    }
    catch (const std::out_of_range& e) {
        std::cerr << "The policy with id " << agentPolicyID;
        std::cerr << " doesn't exist" << std::endl;
    }
    agent_data->setPolicy(IDToPolicyMap[agentPolicyID]);

    ++agentIndex;
  } while ((agentElement = agentElement->NextSiblingElement())!=NULL);

}



void XMLParser::save(const std::string &filename, World* world)
{
  FILE * xmlFile;
  xmlFile = fopen(filename.data(), "w");
  if (xmlFile == NULL)
  {
    std::cerr << "Can't open file!" << std::endl;
    return;
  }
  tinyxml2::XMLPrinter printer(xmlFile);
  printer.OpenElement("World");
  printer.OpenElement("Agents");
  for (Agent* agent : world->getAgents())
  {
    //id and radius
    printer.OpenElement("Agent");
    printer.PushAttribute("id", agent->getID());
    printer.PushAttribute("rad", agent->getRadius());

    //position
    printer.OpenElement("pos");
    printer.PushAttribute("x", agent->getPosition().x());
    printer.PushAttribute("y", agent->getPosition().y());
    printer.CloseElement();

    //goal
    printer.OpenElement("goal");
    printer.PushAttribute("x", agent->getGoal().x());
    printer.PushAttribute("y", agent->getGoal().y());
    printer.CloseElement();


    //policy
    printer.OpenElement("policy");
    for (int i = 0; i < agent->getPolicy()->getCostFunctionCount(); ++i)
    {
      printer.OpenElement("costfunction");

      printer.PushAttribute("name", agent->getPolicy()->getCostFunctions()[i]->getName().data());
      printer.PushAttribute("coeff", agent->getPolicy()->getParameters()[i]);
      printer.CloseElement();

    }
    printer.CloseElement();
    printer.CloseElement();
  }
  printer.CloseElement();
  printer.CloseElement();


  fclose(xmlFile);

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