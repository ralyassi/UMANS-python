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

class Agent;
class Obstacle;

class XMLParser
{
public:
    XMLParser();

    void load(const std::string &filename);
    void save(const std::string &filename);

    std::vector<Agent*> agents;
    std::vector<Obstacle*> obstacles;

};

#endif // _XML_PARSER_H
