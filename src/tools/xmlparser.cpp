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

bool XMLParser::loadMasterConfig(const std::string &filename, CrowdSimulator * crowdsimulator)
{
	// Parse the XML into the property tree.
	// If the path cannot be resolved, an exception is thrown.
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.data());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Could not load or parse XML file at " << filename << std::endl;
		return false;
	}

    // read path of other config file
	tinyxml2::XMLHandle simConfigPath = doc.FirstChildElement("configPath");

	if (tinyxml2::XMLElement* simConfigPathElt = simConfigPath.ToElement())
	{
		// Location of the config file should be relative to the location of the *main* config file.
		// Check if the main config file lies in a subfolder.
		auto endOfPath = filename.find_last_of('/');
		std::string mainPath = (endOfPath == std::string::npos ? "" : filename.substr(0, endOfPath+1));
		loadConfig(mainPath + simConfigPathElt->Attribute("path"), crowdsimulator);
		return true;
	}
	else
	{
		std::cerr << "Error: No paths for configuration in the XML file" << std::endl;
		return false;
	}
}

bool XMLParser::loadConfig(const std::string &filename, CrowdSimulator * crowdsimulator)
{
	// Parse the XML into the property tree.
	// If the path cannot be resolved, an exception is thrown.
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.data());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Could not load or parse XML file at " << filename << std::endl;
		return false;
	}

	tinyxml2::XMLHandle docHandle(&doc);

	WorldBase * world;
	//read the simulation parameters
	tinyxml2::XMLHandle simulationHandle = docHandle.FirstChildElement("Simulation");
	if (tinyxml2::XMLElement* simulationElement = simulationHandle.ToElement())
	{
		const char* type;
		if (simulationElement->QueryStringAttribute("world_type", &type) == tinyxml2::XMLError::XML_SUCCESS)
			crowdsimulator->createNewWorld(StringToWorldType(type));
		else
		{
			std::cerr << "Warning: No world_type in the XML file. Selecting default type (Infinite)." << std::endl;
			crowdsimulator->createNewWorld(WorldType::INFINITE);
		}
		world = crowdsimulator->getWorld();
		if (world->getType() == WorldType::TORIC)
		{
			float size;
			if (simulationElement->QueryFloatAttribute("world_size", &size) == tinyxml2::XMLError::XML_SUCCESS)
			{
				WorldToric *toric = static_cast<WorldToric*>(world);
				toric->SetWorldSize(size);
			}
			else
			{
				std::cerr << "Error: No world_size in the XML file for toric world." << std::endl;
				return false;
			}
		}

		int iterations;
		simulationElement->QueryIntAttribute("iterations", &iterations);
		world->setIterations(iterations);
		float delta_time;
		simulationElement->QueryFloatAttribute("delta_time", &delta_time);
		world->setDeltaTime(delta_time);
	}
	else
	{
		std::cerr << "Error: No simulation parameters in the XML file" << std::endl;
		return false;
	}

	//start by parsing the policies, because the agents reference them
	tinyxml2::XMLHandle policyHandle = docHandle.FirstChildElement("World").FirstChildElement("Policies").FirstChildElement("Policy");
	if (!policyHandle.ToElement())
	{
		std::cerr << "Error: Could not find any Policy nodes in the XML file!" << std::endl;
		return false;
	}

	// read all policies one by one
	tinyxml2::XMLElement* policyElement = policyHandle.ToElement();
	while (policyElement != nullptr)
	{
		Policy* pl = new Policy();

		// load the ID
		int policyID;
		policyElement->QueryIntAttribute("id", &policyID);

		// Optimization method
		auto methodName = policyElement->Attribute("OptimizationMethod");
		OptimizationMethod method = OptimizationMethodFromString(methodName == nullptr ? "" : methodName);
		if (method == OptimizationMethod::ERROR)
		{
			std::cerr << "Error in Policy " << policyID << ": Optimization method invalid." << std::endl;
			return false;
		}
		pl->setOptimizationMethod(method);

		// Relaxation time (optional)
		float relaxationTime = 0;
		if (policyElement->QueryFloatAttribute("RelaxationTime", &relaxationTime) == tinyxml2::XMLError::XML_SUCCESS)
			pl->setRelaxationTime(relaxationTime);

		// Force scale (optional)
		float contactForceScale = 0;
		if (policyElement->QueryFloatAttribute("ContactForceScale", &contactForceScale) == tinyxml2::XMLError::XML_SUCCESS)
			pl->setContactForceScale(contactForceScale);

		// Sampling parameters
		if (method == OptimizationMethod::SAMPLING)
		{
			SamplingParameters params;
			policyElement->QueryAttribute("SamplingAngle", &params.angle);
			policyElement->QueryAttribute("SpeedSamples", &params.speedSamples);
			policyElement->QueryAttribute("AngleSamples", &params.angleSamples);
			policyElement->QueryAttribute("RandomSamples", &params.randomSamples);

			// base velocity (= origin of the cone or circle being sampled)
			const char * res = policyElement->Attribute("SamplingBase");
			if (res != nullptr)
			{
				SamplingBase method = SamplingBaseFromString(res);
				if (method == SamplingBase::ERROR)
					std::cerr << "Policy " << policyID << ": sampling base invalid, using default (zero)." << std::endl;
				else
					params.base = method;
			}

			// base direction (= central direction of the cone or circle)
			res = policyElement->Attribute("SamplingBaseDirection");
			if (res != nullptr)
			{
				SamplingBaseDirection method = SamplingBaseDirectionFromString(res);
				if (method == SamplingBaseDirection::ERROR)
					std::cerr << "Policy " << policyID << ": sampling base direction invalid, using default (current velocity)." << std::endl;
				else
					params.baseDirection = method;
			}

			// radius (= radius of the cone or circle)
			res = policyElement->Attribute("SamplingRadius");
			if (res != nullptr)
			{
				SamplingRadius method = SamplingRadiusFromString(res);
				if (method == SamplingRadius::ERROR)
					std::cerr << "Policy " << policyID << ": sampling radius type invalid, using default (preferred speed)." << std::endl;
				else
					params.radius = method;
			}

			// type of sampling (= random or regular)
			res = policyElement->Attribute("SamplingType");
			if (res != nullptr)
			{
				SamplingType method = SamplingTypeFromString(res);
				if (method == SamplingType::ERROR)
					std::cerr << "Policy " << policyID << ": sampling type invalid, using default (regular)." << std::endl;
				else
					params.type = method;
			}

			pl->setSamplingParameters(params);
		}

		// read all cost functions that belong to the policy
		tinyxml2::XMLElement* funcElement = policyElement->FirstChildElement("costfunction");
		if (!funcElement)
		{
			std::cerr << "Error: Policy " << policyID;
			std::cerr << "needs at least one cost function element" << std::endl;
			return false;
		}

		// instantiate all these costFunctions
		while (funcElement != nullptr)
		{
			const auto& costFunctionName = funcElement->Attribute("name");
			std::shared_ptr<CostFunction> costFunction = CostFunctionFactory::CreateCostFunction(costFunctionName);
			if (costFunction)
				pl->addCostFunction(costFunction, CostFunctionParameters(funcElement));

			funcElement = funcElement->NextSiblingElement();
		}

		// save the policy in the simulator
		world->addPolicy(policyID, pl);

		// go to the next policy element
		policyElement = policyElement->NextSiblingElement();
	}


	// read agent data

	tinyxml2::XMLHandle agentHandle = docHandle.FirstChildElement("World").FirstChildElement("Agents").FirstChildElement("Agent");
	if (!agentHandle.ToElement())
	{
		std::cerr << "Error: Could not find any Agent in the XML file!" << std::endl;
		return false;
	}

	// load the agents one by one
	tinyxml2::XMLElement* agentElement = agentHandle.ToElement();
	while (agentElement != nullptr)
	{
		// optional ID
		int agentID = -1;
		agentElement->QueryIntAttribute("id", &agentID);

		// optional agent parameters (if they are not provided, we use the default ones)
		Agent::Settings settings; 
		agentElement->QueryFloatAttribute("rad", &settings.radius_);
		agentElement->QueryFloatAttribute("pref_speed", &settings.preferred_speed_);
		agentElement->QueryFloatAttribute("max_speed", &settings.max_speed_);
		agentElement->QueryFloatAttribute("max_acceleration", &settings.max_acceleration_);
		agentElement->QueryBoolAttribute("remove_at_goal", &settings.remove_at_goal_);

		// position
		float x, y;
		tinyxml2::XMLElement* positionElement = agentElement->FirstChildElement("pos");
		if (!positionElement)
		{
			std::cerr << "Error: Agent " << agentID << " needs a position element." << std::endl;
			return false;
		}
		positionElement->QueryFloatAttribute("x", &x);
		positionElement->QueryFloatAttribute("y", &y);
		Vector2D position(x, y);
		
		// policy
		tinyxml2::XMLElement* policyElement = agentElement->FirstChildElement("Policy");
		if (!policyElement)
		{
			std::cerr << "Error: Agent " << agentID << "needs a policy element." << std::endl;
			return false;
		}
		
		int agentPolicyID;
		policyElement->QueryIntAttribute("id", &agentPolicyID);
		auto policy = world->getPolicy(agentPolicyID);
		if (policy == nullptr)
		{
			std::cerr << "Error: The policy with id " << agentPolicyID << " doesn't exist." << std::endl;
			return false;
		}
		
		settings.policy_ = policy;

		// optional start time
		float startTime = 0;
		agentElement->QueryFloatAttribute("start_time", &startTime);

		// --- Add the agent to the world.

		Agent* agent = world->addAgent(position, settings, (agentID >= 0 ? (size_t)agentID : std::numeric_limits<size_t>::max()), startTime);
		
		// optional goal
		Vector2D goal = position;
		tinyxml2::XMLElement* goalElement = agentElement->FirstChildElement("goal");
		if (!goalElement)
		{
			std::cerr << "Warning: Agent " << agentID << " has no goal element." << std::endl;
			std::cerr << "This agent will not move." << std::endl;
		}
		else
		{
			goalElement->QueryFloatAttribute("x", &x);
			goalElement->QueryFloatAttribute("y", &y);
			goal = Vector2D(x, y);
		}

		agent->setGoal(goal);

		// go to the next agent element
		agentElement = agentElement->NextSiblingElement();
	} 

	return true;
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