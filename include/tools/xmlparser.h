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
  @file		xmlparser.h
  @class	XMLParser
  @date    	22/6/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#ifndef _XML_PARSER_H
#define _XML_PARSER_H

#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/foreach.hpp>
#include <string>
#include <iostream>

namespace pt = boost::property_tree;

class XMLParser
{
public:
    struct Point2f {
        Point2f() {}
        Point2f(float x_, float y_):x(x_), y(y_) {}
        float x,y;
    };
    struct AgentData {
        int id;
        float radius;
        Point2f pos;
        Point2f goal;
        enum GoalType {eGoalDir, eGoalLoc} goal_type;

        //! @todo: how to write coefficients in the xml file?
        //std::vector<float> policy_coeffs;
    };

    struct ObstacleData
    {
        std::vector<Point2f> points;
    };

    std::vector<AgentData> agents;
    std::vector<ObstacleData> obstacles;

    XMLParser();

    void load(const std::string &filename);

    void save(const std::string &filename);


};

#endif // _XML_PARSER_H
