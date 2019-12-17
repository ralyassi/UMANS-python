/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

#ifndef _XML_PARSER_H
#define _XML_PARSER_H

#include <string>
#include <iostream>
#include <vector>
#include "tools/vector2D.h"
#include "tinyxml2.h"

class CrowdSimulator;

class XMLParser
{
public:
    XMLParser();

    bool loadMasterConfig(const std::string &filename, CrowdSimulator * crowdsimulator);
	bool loadConfig(const std::string &filename, CrowdSimulator * crowdsimulator);
};

/*
*
* Helper class to read cost function parameters from XML file.
*
*/
class CostFunctionParameters {
	tinyxml2::XMLElement*  xml;
public:
	CostFunctionParameters(tinyxml2::XMLElement*  v) : xml(v) {}
	
	bool ReadInt(const std::string &name, int &value) const;
	bool ReadFloat(const std::string &name, float &value) const;
	bool ReadBool(const std::string &name, bool &value) const;
	bool ReadString(const std::string &name, std::string &value) const;
	//Parses a vector. In the xml each component is written as individual floats with the following format: namex=x namey=y
	bool ReadVector(const std::string &name, Vector2D &value) const;
};

#endif // _XML_PARSER_H
