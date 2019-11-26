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


#include "tools/xmlparser.h"
#include "core/agent.h"
#include "core/obstacle.h"
#include "core/worldBase.h"
#include "core/worldToric.h"
#include "core/costFunctionFactory.h"
#include "core/crowdSimulator.h"
#include <fstream>
#include <map>

XMLParser::XMLParser()
{

}

void XMLParser::loadMasterConfig(const std::string &filename, CrowdSimulator * crowdsimulator){
	// Parse the XML into the property tree.
	// If the path cannot be resolved, an exception is thrown.
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.data());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Could not load or parse XML file at " << filename << std::endl;
		return;
	}

    // read path of other config file
	tinyxml2::XMLHandle simConfigPath = doc.FirstChildElement("configPath");

	if (tinyxml2::XMLElement* simConfigPathElt = simConfigPath.ToElement())
	{
		// Location of the config file should be relative to the location of the *main* config file.
		// Check if the main config file lies in a subfolder.
		auto endOfPath = filename.find_last_of('/');
		std::string mainPath = (endOfPath == std::string::npos ? "" : filename.substr(0, endOfPath+1));
		load(mainPath + simConfigPathElt->Attribute("path"), crowdsimulator);
	}
    else
		std::cerr << "Warning: No paths for configuration in the XML file" << std::endl;
}

void XMLParser::load(const std::string &filename, CrowdSimulator * crowdsimulator)
{
	// Parse the XML into the property tree.
	// If the path cannot be resolved, an exception is thrown.
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.data());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Could not load or parse XML file at " << filename << std::endl;
		return;
	}

	tinyxml2::XMLHandle docHandle(&doc);

	WorldBase * world;
  //read the simulation parameters
  tinyxml2::XMLHandle simulationHandle = docHandle.FirstChildElement("Simulation");
  if (tinyxml2::XMLElement* simulationElement = simulationHandle.ToElement()) {
	const char* type;
	if (simulationElement->QueryStringAttribute("world_type", &type) == tinyxml2::XMLError::XML_SUCCESS) {
		crowdsimulator->createNewWorld(StringToWorldType(type));
	}
	else {
		std::cerr << "Warning: No world_type in the XML file. Selecting default type (Infinite)." << std::endl;
		crowdsimulator->createNewWorld(WorldType::INFINITE);
	}
	world = crowdsimulator->getWorld();
	if (world->getType() == WorldType::TORIC) {
		float size;
		if (simulationElement->QueryFloatAttribute("world_size", &size) == tinyxml2::XMLError::XML_SUCCESS) {
			WorldToric *toric = static_cast<WorldToric*>(world);
			toric->SetWorldSize(size);
		}
		else {
			std::cerr << "Error: No world_size in the XML file for toric world." << std::endl;
			return;
		}
	}
    int iterations;
    simulationElement->QueryIntAttribute("iterations", &iterations);
    world->setIterations(iterations);
    float delta_time;
    simulationElement->QueryFloatAttribute("delta_time", &delta_time);
    world->setDeltaTime(delta_time);
  }
  else {
    std::cerr << "Warning: No simulation parameters in the XML file" << std::endl;
  }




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
		//Optimization method
		std::string OptMethod = policyElement->Attribute("OptimizationMethod");
		OptimizationMethod method = MethodFromString(OptMethod);
		if (method == OptimizationMethod::ERROR) {
			std::cerr << "Policy " << policyIndex;
			std::cerr << " Optimization method invalid." << std::endl;
			return;
		}
		pl->setOptimizationMethod(method);

		//Sampling parameters
		if (method == OptimizationMethod::SAMPLING) {
			SamplingParameters params;
			policyElement->QueryAttribute("Angle", &params.angle);
			policyElement->QueryAttribute("SpeedSamples", &params.speedSamples);
			policyElement->QueryAttribute("AngleSamples", &params.angleSamples);
			policyElement->QueryAttribute("RandomSamples", &params.randomSamples);

			const char * res = policyElement->Attribute("BaseCone");
			std::string baseconestr = "null";
			if (res != NULL) {
				baseconestr = res;
			}
			res = policyElement->Attribute("BaseConeDirection");
			std::string baseconedirstr = "null";
			if (res != NULL) {
				baseconedirstr = res;
			}
			res = policyElement->Attribute("SamplingRadiusType");
			std::string samplingradiusstr = "null";
			if (res != NULL) {
				samplingradiusstr = res;
			}
			res = policyElement->Attribute("SamplingType");
			std::string samplingtypestr = "null";
			if (res != NULL) {
				samplingtypestr = res;
			}
			//std::string baseconestr = policyElement->Attribute("BaseCone");
			//std::string baseconedirstr = policyElement->Attribute("BaseConeDirection");
			//std::string samplingradiusstr = policyElement->Attribute("SamplingRadiusType");
			//std::string samplingtypestr = policyElement->Attribute("SamplingType");
			
			if (baseconestr != "null") {
				BaseCone method = BaseConeFromString(baseconestr);
				if (method == BaseCone::ERROR) {
					std::cerr << "Policy " << policyIndex;
					std::cerr << " base cone invalid, using default (zero)." << std::endl;
				}
				else {
					params.baseCone = method;
				}
			}
			if (baseconestr != "null") {
				BaseConeDirection method = BaseConeDirectionFromString(baseconedirstr);
				if (method == BaseConeDirection::ERROR) {
					std::cerr << "Policy " << policyIndex;
					std::cerr << " base cone direction invalid, using default (current velocity)." << std::endl;
				}
				else {
					params.baseConeDirection = method;
				}
			}
			if (baseconestr != "null") {
				SamplingRadius method = SamplingRadiusFromString(samplingradiusstr);
				if (method == SamplingRadius::ERROR) {
					std::cerr << "Policy " << policyIndex;
					std::cerr << " sampling radius type invalid, using default (preferred speed)." << std::endl;
				}
				else {
					params.samplingRadius = method;
				}
			}
			if (baseconestr != "null") {
				SamplingType method = SamplingTypeFromString(samplingtypestr);
				if (method == SamplingType::ERROR) {
					std::cerr << "Policy " << policyIndex;
					std::cerr << " sampling type invalid, using default (regular)." << std::endl;
				}
				else {
					params.type = method;
				}
			}
			pl->setSamplingParameters(params);
		}


		tinyxml2::XMLElement* funcElement = policyElement->FirstChildElement("costfunction");
		if (!funcElement) {
			std::cerr << "Policy " << policyIndex;
			std::cerr << "needs at least one cost function element" << std::endl;
			return;
		}



		do
		{

			std::string costFunctionName;
			costFunctionName = funcElement->Attribute("name");
			std::shared_ptr<CostFunction> costFunction;
			costFunction =
				CostFunctionFactory::CreateCostFunction(costFunctionName);
			if (costFunction) {
				pl->addCostFunction(costFunction, CostFunctionParameters(funcElement));
			}

		} while ((funcElement = funcElement->NextSiblingElement()) != nullptr);

		++policyIndex;


	} while ((policyElement = policyElement->NextSiblingElement()) != nullptr);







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
		//int id;
		float value;
		//agentElement->QueryIntAttribute("id", &id);
        //agent_data->setID(id); //Automatically set


		agentElement->QueryFloatAttribute("rad", &value);
        agent_data->setRadius(value);
        agentElement->QueryFloatAttribute("pref_speed", &value);
        agent_data->setPreferredSpeed(value);
        agentElement->QueryFloatAttribute("max_speed", &value);
        agent_data->setMaximumSpeed(value);




		//position
		tinyxml2::XMLElement* positionElement = agentElement->FirstChildElement("pos");
		if (!positionElement) {
			std::cerr << "Agent " << agentIndex << " needs a position element" << std::endl;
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
		catch (const std::out_of_range& /*e*/) {
			std::cerr << "The policy with id " << agentPolicyID;
			std::cerr << " doesn't exist" << std::endl;
		}
		agent_data->setPolicy(IDToPolicyMap[agentPolicyID]);

		++agentIndex;
	} while ((agentElement = agentElement->NextSiblingElement()) != nullptr);

}

bool CostFunctionParameters::ReadInt(const std::string &name, int &value) const {
	if (xml->QueryAttribute(name.c_str(), &value) == tinyxml2::XML_SUCCESS) {
		return true;
	}
	return false;
}
bool CostFunctionParameters::ReadFloat(const std::string &name, float &value) const {
	if (xml->QueryAttribute(name.c_str(), &value) == tinyxml2::XML_SUCCESS) {
		return true;
	}
	return false;
}
bool CostFunctionParameters::ReadBool(const std::string &name, bool &value) const {
	if (xml->QueryAttribute(name.c_str(), &value) == tinyxml2::XML_SUCCESS) {
		return true;
	}
	return false;
}
bool CostFunctionParameters::ReadString(const std::string &name, std::string &value) const {
	const char * str = 0;
	if (xml->QueryStringAttribute(name.c_str(), &str) == tinyxml2::XML_SUCCESS) {
		value = std::string(str);
		delete[] str;
		return true;
	}
	return false;
}

bool CostFunctionParameters::ReadVector(const std::string &name, Vector2D &value) const {
	float x, y;
	bool success = true;
	if (!ReadFloat(name + "x", x)) {
		success = false;
	}
	if (!ReadFloat(name + "y", y)) {
		success = false;
	}
	if (success) {
		value.set(x, y);
	}
	return success;
}