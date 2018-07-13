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
