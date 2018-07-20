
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


#include <tools/xmlparser.h>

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
            AgentData agent_data;
            agent_data.id = agent_node.second.get_child("<xmlattr>").get<int>("id");
            agent_data.radius = agent_node.second.get_child("<xmlattr>").get<float>("rad");

            const pt::ptree & pos_node = agent_node.second.get_child("pos");
            agent_data.pos.x = pos_node.get<float>("<xmlattr>.x");
            agent_data.pos.y = pos_node.get<float>("<xmlattr>.y");

            const pt::ptree & goal_node = agent_node.second.get_child("goal");
            agent_data.goal.x = goal_node.get<float>("<xmlattr>.x");
            agent_data.goal.y = goal_node.get<float>("<xmlattr>.y");
            std::string goal_type_str = goal_node.get<std::string>("<xmlattr>.type");
            if(goal_type_str.compare("dir") == 0)
                agent_data.goal_type = AgentData::eGoalDir;
            else //if(goal_type_str.compare("loc") == 0)
                agent_data.goal_type = AgentData::eGoalLoc;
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
            ObstacleData obstacle_data;
            BOOST_FOREACH(const pt::ptree::value_type & vertex_node, obstacle_node.second)
            {
                Point2f vertex;
                vertex.x = vertex_node.second.get<float>("<xmlattr>.x");
                vertex.y = vertex_node.second.get<float>("<xmlattr>.y");
                obstacle_data.points.push_back(vertex);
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
            for(size_t j=0; j<obstacles[i].points.size(); j++)
            {
                pt::ptree &vertex_node = obs_node.add("vertex", "");
                vertex_node.put("<xmlattr>.x", obstacles[i].points[j].x);
                vertex_node.put("<xmlattr>.y", obstacles[i].points[j].y);
            }
        }

        for(size_t i=0; i<agents.size(); i++)
        {
            pt::ptree &agent_node = tree.add("World.Agents.Agent", "");
            agent_node.put("<xmlattr>.id", agents[i].id);
            agent_node.put("<xmlattr>.rad", agents[i].radius);
            agent_node.put("pos.<xmlattr>.x", agents[i].pos.x);
            agent_node.put("pos.<xmlattr>.y", agents[i].pos.y);
            agent_node.put("goal.<xmlattr>.x", agents[i].goal.x);
            agent_node.put("goal.<xmlattr>.y", agents[i].goal.y);
            agent_node.put("goal.<xmlattr>.type", (agents[i].goal_type==AgentData::eGoalDir)? "dir":"loc");
        }

        pt::write_xml(filename, tree);
    } catch(...) {
        std::cerr << "Some problem occured during writing XML file!" << std::endl;
    }
}
