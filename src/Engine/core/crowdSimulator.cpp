/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <core/crowdSimulator.h>

#include <tools/HelperFunctions.h>
#include <tools/TrajectoryCSVWriter.h>
#include <core/worldInfinite.h>
#include <core/worldToric.h>
#include <core/costFunctionFactory.h>
#include <memory>
#include <clocale>
#include <filesystem>
#include <random>

CrowdSimulator::CrowdSimulator()
{
	CostFunctionFactory::RegisterAllCostFunctions();
	writer_ = nullptr;
	end_time_ = MaxFloat;
}

void CrowdSimulator::StartCSVOutput(const std::string &dirname, bool flushImmediately)
{
	// create the CSV writer if it did not exist yet
	if (writer_ == nullptr)
		writer_ = new TrajectoryCSVWriter(flushImmediately);

	// try to set the directory
	if (!writer_->SetOutputDirectory(dirname))
	{
		std::cerr << "Error: Could not set CSV output directory to " << dirname << "." << std::endl
			<< "The program will be unable to write CSV output." << std::endl;
		delete writer_;
		writer_ = nullptr;
	}
}

void CrowdSimulator::StopCSVOutput()
{
	if (writer_ != nullptr)
	{
		delete writer_;
		writer_ = nullptr;
	}
}

CrowdSimulator::~CrowdSimulator()
{
	// delete the CSV writer?
	if (writer_ != nullptr)
		delete writer_;

	// delete all policies
	for (auto& policy : policies_)
		delete policy.second;
	policies_.clear();

	// Note: We do NOT clear the CostFunctionFactory registry here, because:
	// 1. The registry is static and shared across all CrowdSimulator instances
	// 2. Clearing it in destructor causes subsequent simulators to have an empty registry
	// 3. The registry remains valid for the entire program lifetime
	// 4. It only needs to be initialized once in the first CrowdSimulator constructor
}

void CrowdSimulator::RunSimulationSteps(int nrSteps)
{
	for (int i = 0; i < nrSteps; ++i)
	{
		world_->DoStep();

		if (writer_ != nullptr)
		{
			double t = world_->GetCurrentTime();
			const auto& agents = world_->GetAgents();

			AgentTrajectoryPoints data;
			for (const Agent* agent : agents)
				data[agent->getID()] = TrajectoryPoint(t, agent->getPosition(), agent->getViewingDirection());

			writer_->AppendAgentData(data);
		}
	}
}

void CrowdSimulator::WriteCurrentStateToCSV()
{
	if (writer_ != nullptr && world_ != nullptr)
	{
		double t = world_->GetCurrentTime();
		const auto& agents = world_->GetAgents();

		AgentTrajectoryPoints data;
		for (const Agent* agent : agents)
			data[agent->getID()] = TrajectoryPoint(t, agent->getPosition(), agent->getViewingDirection());

		writer_->AppendAgentData(data);
	}
}

void CrowdSimulator::RunSimulationUntilEnd(bool showProgressBar, bool measureTime)
{
	if (end_time_ == MaxFloat || end_time_ <= 0)
	{
		std::cerr << "Error: The end time of the simulation is not correctly specified." << std::endl
			<< "The simulation cannot be run because it is unclear when it should end." << std::endl;
		return;
	}

	const int nrIterations_ = (int)ceilf(end_time_ / world_->GetDeltaTime());

	// get the current system time; useful for time measurements later on
	const auto& startTime = HelperFunctions::GetCurrentTime();

	if (showProgressBar)
	{
		// do the simulation in K blocks, and show a progress bar with K blocks
		const int nrProgressBarBlocks = 20;
		int nrIterationsPerBlock = nrIterations_ / nrProgressBarBlocks;
		int nrIterationsDone = 0;

		// - print an empty progress bar first, to indicate how long the real bar will be
		std::string progressBar = "Simulation progress: |";
		for (int i = 0; i < nrProgressBarBlocks; ++i)
			progressBar += "-";
		progressBar += "|100%";
		std::cout << std::endl << progressBar << std::endl;

		// - on a new line, start writing a new progress bar
		std::cout << "                     [";
		for (int i = 0; i < nrProgressBarBlocks; ++i)
		{
			// run a block of iterations
			int nrIterationsToDo = (i+1 == nrProgressBarBlocks ? nrIterations_ - nrIterationsDone : nrIterationsPerBlock);
			RunSimulationSteps(nrIterationsToDo);

			// augment the progress bar
			std::cout << "#" << std::flush;
			nrIterationsDone += nrIterationsToDo;
		}
		std::cout << "]" << std::endl << std::endl;
	}
	else
	{
		// do all steps at once without any printing
		RunSimulationSteps(nrIterations_);
	}

	if (measureTime)
	{
		// report running times
		const auto& endTime = HelperFunctions::GetCurrentTime();
		const auto& timeSpent = HelperFunctions::GetIntervalMilliseconds(startTime, endTime);

		std::cout << "Time simulated: " << world_->GetCurrentTime() << " seconds." << std::endl;
		std::cout << "Computation time used: " << timeSpent / 1000 << " seconds." << std::endl;
	}

	if (writer_ != nullptr)
		writer_->Flush();
}

#pragma region [Loading a configuration file]

std::string getFolder(const std::string& filename)
{
	std::filesystem::path path(filename);
	path.remove_filename();
	return path.string();
}

bool CrowdSimulator::FromConfigFile_loadWorld(const tinyxml2::XMLElement* worldElement)
{
	// load the world type
	WorldBase::Type worldType = WorldBase::Type::UNKNOWN_WORLD_TYPE;
	const char* type = worldElement->Attribute("type");
	if (type != nullptr)
		worldType = WorldBase::StringToWorldType(type);

	if (worldType == WorldBase::Type::UNKNOWN_WORLD_TYPE)
	{
		std::cerr << "Warning: No valid world type specified in the XML file. Selecting default type (Infinite)." << std::endl;
		worldType = WorldBase::Type::INFINITE_WORLD;
	}

	if (worldType == WorldBase::Type::INFINITE_WORLD)
	{
		world_ = std::make_unique<WorldInfinite>();
	}

	// for toric worlds, load the width and height
	else if (worldType == WorldBase::Type::TORIC_WORLD)
	{
		float width = -1, height = -1;
		worldElement->QueryFloatAttribute("width", &width);
		worldElement->QueryFloatAttribute("height", &height);

		if (width > 0 && height > 0)
		{
			world_ = std::make_unique<WorldToric>(width, height);
			std::cout << "Created Toric world, width " << width << " and height " << height << "." << std::endl;
		}
		else
		{
			std::cerr << "Error: No valid size specified for the toric world in the XML file." << std::endl
				<< "Make sure to specify a non-negative width and height." << std::endl;
			return false;
		}
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadPoliciesBlock_ExternallyOrNot(const tinyxml2::XMLElement* xmlBlock, const std::string& fileFolder)
{
	// - if this block refers to another file, read it
	const char* externalFilename = xmlBlock->Attribute("file");
	if (externalFilename != nullptr)
	{
		tinyxml2::XMLDocument externalDoc;
		externalDoc.LoadFile((fileFolder + externalFilename).data());
		if (externalDoc.ErrorID() != 0)
		{
			std::cerr << "Could not load or parse Policies XML file at " << (fileFolder + externalFilename) << "." << std::endl
				<< "Please check this file location, or place your Policies in the main XML file itself." << std::endl;
			return false;
		}

		return FromConfigFile_loadPoliciesBlock(externalDoc.FirstChildElement("Policies"));
	}

	// - otherwise, read the agents straight from the file itself
	return FromConfigFile_loadPoliciesBlock(xmlBlock);
}

bool CrowdSimulator::FromConfigFile_loadAgentsBlock_ExternallyOrNot(const tinyxml2::XMLElement* xmlBlock, const std::string& fileFolder)
{
	// - if this block refers to another file, read it
	const char* externalFilename = xmlBlock->Attribute("file");
	if (externalFilename != nullptr)
	{
		tinyxml2::XMLDocument externalDoc;
		externalDoc.LoadFile((fileFolder + externalFilename).data());
		if (externalDoc.ErrorID() != 0)
		{
			std::cerr << "Could not load or parse Agents XML file at " << (fileFolder + externalFilename) << "." << std::endl
				<< "Please check this file location, or place your Agents in the main XML file itself." << std::endl;
			return false;
		}

		return FromConfigFile_loadAgentsBlock(externalDoc.FirstChildElement("Agents"));
	}

	// - otherwise, read the agents straight from the file itself
	return FromConfigFile_loadAgentsBlock(xmlBlock);
}

bool CrowdSimulator::FromConfigFile_loadObstaclesBlock_ExternallyOrNot(const tinyxml2::XMLElement* xmlBlock, const std::string& fileFolder)
{
	// - if this block refers to another file, read it
	const char* externalFilename = xmlBlock->Attribute("file");
	if (externalFilename != nullptr)
	{
		tinyxml2::XMLDocument externalDoc;
		externalDoc.LoadFile((fileFolder + externalFilename).data());
		if (externalDoc.ErrorID() != 0)
		{
			std::cerr << "Could not load or parse Obstacles XML file at " << (fileFolder + externalFilename) << "." << std::endl
				<< "Please check this file location, or place your Obstacles in the main XML file itself." << std::endl;
			return false;
		}

		return FromConfigFile_loadObstaclesBlock(externalDoc.FirstChildElement("Obstacles"));
	}

	// - otherwise, read the agents straight from the file itself
	return FromConfigFile_loadObstaclesBlock(xmlBlock);
}

bool CrowdSimulator::FromConfigFile_loadPoliciesBlock(const tinyxml2::XMLElement* xmlBlock)
{
	// load the elements one by one
	const tinyxml2::XMLElement* element = xmlBlock->FirstChildElement();
	while (element != nullptr)
	{
		// load a single element
		if (!FromConfigFile_loadSinglePolicy(element))
			return false;

		// go to the next element
		element = element->NextSiblingElement("Policy");
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadAgentsBlock(const tinyxml2::XMLElement* xmlBlock)
{
	// load the elements one by one
	const tinyxml2::XMLElement* element = xmlBlock->FirstChildElement();
	while (element != nullptr)
	{
		// load a single element
		if (!FromConfigFile_loadSingleAgent(element))
			return false;

		// go to the next element
		element = element->NextSiblingElement("Agent");
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadObstaclesBlock(const tinyxml2::XMLElement* xmlBlock)
{
	// load the elements one by one
	const tinyxml2::XMLElement* element = xmlBlock->FirstChildElement();
	while (element != nullptr)
	{
		// load a single element
		if (!FromConfigFile_loadSingleObstacle(element))
			return false;

		// go to the next element
		element = element->NextSiblingElement("Obstacle");
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadSinglePolicy(const tinyxml2::XMLElement* policyElement)
{
	// --- Read mandatory parameters

	// Unique policy ID
	int policyID;
	policyElement->QueryIntAttribute("id", &policyID);

	// Optimization method
	auto methodName = policyElement->Attribute("OptimizationMethod");
	Policy::OptimizationMethod method;
	if (!Policy::OptimizationMethodFromString(methodName == nullptr ? "" : methodName, method))
	{
		std::cerr << "Error in Policy " << policyID << ": Optimization method invalid." << std::endl;
		return false;
	}

	// Sampling parameters
	SamplingParameters params;
	if (method == Policy::OptimizationMethod::SAMPLING)
	{
		policyElement->QueryAttribute("SamplingAngle", &params.angle);
		policyElement->QueryAttribute("SpeedSamples", &params.speedSamples);
		policyElement->QueryAttribute("AngleSamples", &params.angleSamples);
		policyElement->QueryAttribute("RandomSamples", &params.randomSamples);
		policyElement->QueryBoolAttribute("IncludeBaseAsSample", &params.includeBaseAsSample);

		// type of sampling (= random or regular)
		const char * res = policyElement->Attribute("SamplingType");
		if (res != nullptr && !SamplingParameters::TypeFromString(res, params.type))
			std::cerr << "Policy " << policyID << ": sampling type invalid, using default (regular)." << std::endl;

		// base velocity (= origin of the cone or circle being sampled)
		res = policyElement->Attribute("SamplingBase");
		if (res != nullptr && !SamplingParameters::BaseFromString(res, params.base))
			std::cerr << "Policy " << policyID << ": sampling base invalid, using default (zero)." << std::endl;

		// base direction (= central direction of the cone or circle)
		res = policyElement->Attribute("SamplingBaseDirection");
		if (res != nullptr && !SamplingParameters::BaseDirectionFromString(res, params.baseDirection))
			std::cerr << "Policy " << policyID << ": sampling base direction invalid, using default (current velocity)." << std::endl;

		// radius (= radius of the cone or circle)
		res = policyElement->Attribute("SamplingRadius");
		if (res != nullptr && !SamplingParameters::RadiusFromString(res, params.radius))
			std::cerr << "Policy " << policyID << ": sampling radius type invalid, using default (preferred speed)." << std::endl;
	}

	// --- Create the policy

	Policy* pl = new Policy(method, params);

	// --- Read optional parameters

	// Relaxation time
	float relaxationTime = 0;
	if (policyElement->QueryFloatAttribute("RelaxationTime", &relaxationTime) == tinyxml2::XMLError::XML_SUCCESS)
		pl->setRelaxationTime(relaxationTime);

	// Force scale
	float contactForceScale = 0;
	if (policyElement->QueryFloatAttribute("ContactForceScale", &contactForceScale) == tinyxml2::XMLError::XML_SUCCESS)
		pl->setContactForceScale(contactForceScale);

	// --- Read and create cost functions

	// read all cost functions that belong to the policy; instantiate them one by one
	auto* funcElement = policyElement->FirstChildElement("costfunction");
	while (funcElement != nullptr)
	{
		const auto& costFunctionName = funcElement->Attribute("name");
		CostFunction* costFunction = CostFunctionFactory::CreateCostFunction(costFunctionName);
		if (costFunction != nullptr)
			pl->AddCostFunction(costFunction, CostFunctionParameters(funcElement));

		funcElement = funcElement->NextSiblingElement();
	}

	if (pl->GetNumberOfCostFunctions() == 0)
	{
		std::cerr << "Error: Policy " << policyID << "needs at least one cost function element" << std::endl;
		delete pl;
		return false;
	}

	// --- Save the policy in the simulator

	if (!AddPolicy(policyID, pl))
	{
		std::cerr << "Error: Failed to add Policy " << policyID << " because its ID is already taken" << std::endl;
		delete pl;
		return false;
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadGroupsBlock_ExternallyOrNot(const tinyxml2::XMLElement* xmlBlock, const std::string& fileFolder)
{
	// - if this block refers to another file, read it
	const char* externalFilename = xmlBlock->Attribute("file");
	if (externalFilename != nullptr)
	{
		tinyxml2::XMLDocument externalDoc;
		externalDoc.LoadFile((fileFolder + externalFilename).data());
		if (externalDoc.ErrorID() != 0)
		{
			std::cerr << "Could not load or parse Groups XML file at " << (fileFolder + externalFilename) << "." << std::endl
				<< "Please check this file location, or place your Groups in the main XML file itself." << std::endl;
			return false;
		}

		return FromConfigFile_loadGroupsBlock(externalDoc.FirstChildElement("Groups"));
	}

	// - otherwise, read the groups straight from the file itself
	return FromConfigFile_loadGroupsBlock(xmlBlock);
}

bool CrowdSimulator::FromConfigFile_loadGroupsBlock(const tinyxml2::XMLElement* xmlBlock)
{
	// load the groups one by one
	const tinyxml2::XMLElement* element = xmlBlock->FirstChildElement("Group");
	while (element != nullptr)
	{
		// load a single group
		if (!FromConfigFile_loadSingleGroup(element))
			return false;

		// go to the next group
		element = element->NextSiblingElement("Group");
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadSingleGroup(const tinyxml2::XMLElement* groupElement)
{
	// --- Read mandatory group ID
	const char* groupIDAttr = groupElement->Attribute("id");
	if (groupIDAttr == nullptr)
	{
		std::cerr << "Error: Group without an id attribute." << std::endl;
		return false;
	}

	AgentGroup group;
	group.id = std::string(groupIDAttr);

	// --- Read optional group properties

	// Starting area
	const char* startingAreaAttr = groupElement->Attribute("startingArea");
	if (startingAreaAttr != nullptr)
		group.startingAreaID = std::string(startingAreaAttr);

	// Target area
	const char* targetAreaAttr = groupElement->Attribute("targetArea");
	if (targetAreaAttr != nullptr)
		group.targetAreaID = std::string(targetAreaAttr);

	// Policy
	int policyID;
	if (groupElement->QueryIntAttribute("policyID", &policyID) == tinyxml2::XMLError::XML_SUCCESS)
		group.policyID = policyID;

	// Agent settings
	groupElement->QueryFloatAttribute("radius", &group.radius);
	groupElement->QueryFloatAttribute("pref_speed", &group.preferredSpeed);
	groupElement->QueryFloatAttribute("max_speed", &group.maxSpeed);
	groupElement->QueryFloatAttribute("max_acceleration", &group.maxAcceleration);

	// Color
	const char* colorAttr = groupElement->Attribute("color");
	if (colorAttr != nullptr)
	{
		// Parse color in format "r,g,b" or just use default
		// For now, we'll skip hex parsing and just use a default color
		group.color = Color(100, 150, 255);
		group.hasColor = true;
	}

	// --- Save the group

	if (groups_.find(group.id) != groups_.end())
	{
		std::cerr << "Warning: Group '" << group.id << "' is defined multiple times. Using the first definition." << std::endl;
		return true;
	}

	groups_[group.id] = group;
	return true;
}

bool CrowdSimulator::FromConfigFile_loadSingleAgent(const tinyxml2::XMLElement* agentElement)
{
	// optional ID
	int agentID = -1;
	agentElement->QueryIntAttribute("id", &agentID);

	// Check if agent belongs to a group
	const char* groupAttr = agentElement->Attribute("group");
	AgentGroup* group = nullptr;
	if (groupAttr != nullptr)
	{
		auto it = groups_.find(std::string(groupAttr));
		if (it == groups_.end())
		{
			std::cerr << "Error: Agent " << agentID << " references non-existent group '" << groupAttr << "'." << std::endl;
			return false;
		}
		group = &(it->second);
	}

	// optional agent parameters (if they are not provided, we use the default ones or group values)
	Agent::Settings settings;
	
	// Use group values as defaults if available
	if (group)
	{
		if (group->radius > 0)
			settings.radius_ = group->radius;
		if (group->preferredSpeed > 0)
			settings.preferred_speed_ = group->preferredSpeed;
		if (group->maxSpeed > 0)
			settings.max_speed_ = group->maxSpeed;
		if (group->maxAcceleration > 0)
			settings.max_acceleration_ = group->maxAcceleration;
		if (group->hasColor)
			settings.color_ = group->color;
	}
	
	// Agent-specific attributes override group defaults
	agentElement->QueryFloatAttribute("rad", &settings.radius_);
	agentElement->QueryFloatAttribute("pref_speed", &settings.preferred_speed_);
	agentElement->QueryFloatAttribute("max_speed", &settings.max_speed_);
	agentElement->QueryFloatAttribute("max_acceleration", &settings.max_acceleration_);
	agentElement->QueryFloatAttribute("mass", &settings.mass_);
	agentElement->QueryBoolAttribute("remove_at_goal", &settings.remove_at_goal_);

	// optional color
	auto* colorElement = agentElement->FirstChildElement("color");
	if (colorElement)
	{
		 int r = -1, g = -1, b = -1;
		 colorElement->QueryIntAttribute("r", &r);
		 colorElement->QueryIntAttribute("g", &g);
		 colorElement->QueryIntAttribute("b", &b);
		 settings.color_ = Color((unsigned short)r, (unsigned short)g, (unsigned short)b);
	}

	// position
	float x = 0, y = 0;
	auto* positionElement = agentElement->FirstChildElement("pos");
	
	// Position might come from group if not explicitly defined
	bool needsPosition = (positionElement == nullptr);
	if (needsPosition && group && !group->startingAreaID.empty())
	{
		// Use group's starting area
		const Polygon2D* startingArea = world_->GetAreaByID(group->startingAreaID);
		if (startingArea == nullptr)
		{
			std::cerr << "Error: Group '" << group->id << "' references non-existent starting area '" << group->startingAreaID << "'." << std::endl;
			return false;
		}
		
		// Create a virtual position element would be complex, so we'll generate the position directly
		needsPosition = false;
	}
	else if (!needsPosition)
	{
		// Position element exists, continue normally
	}
	else
	{
		std::cerr << "Error: Agent " << agentID << " needs a position element or a group with startingArea." << std::endl;
		return false;
	}
	
	// Check if position is specified by area or by coordinates
	const char* areaAttr = (positionElement != nullptr) ? positionElement->Attribute("area") : nullptr;
	std::string areaID;
	
	// If no explicit area attribute, try to use group's starting area
	if (areaAttr == nullptr && group && !group->startingAreaID.empty())
		areaID = group->startingAreaID;
	else if (areaAttr != nullptr)
		areaID = std::string(areaAttr);
	
	Vector2D position(0, 0);
	
	if (!areaID.empty())
	{
		// Position is defined by a starting area - generate random position in that area
		const Polygon2D* startingArea = world_->GetAreaByID(areaID);
		if (startingArea == nullptr)
		{
			std::cerr << "Error: Agent " << agentID << " references non-existent starting area '" << areaID << "'." << std::endl;
			return false;
		}
		
		// Generate a random position inside the area
		// Using a simple bounding box approach with rejection sampling
		const auto& vertices = startingArea->GetVertices();
		Vector2D minPt = vertices[0];
		Vector2D maxPt = vertices[0];
		for (const auto& v : vertices)
		{
			minPt.x = std::min(minPt.x, v.x);
			minPt.y = std::min(minPt.y, v.y);
			maxPt.x = std::max(maxPt.x, v.x);
			maxPt.y = std::max(maxPt.y, v.y);
		}
		
		// Rejection sampling: generate random points until we find one inside
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_real_distribution<> disX(minPt.x, maxPt.x);
		std::uniform_real_distribution<> disY(minPt.y, maxPt.y);
		
		do {
			position.x = static_cast<float>(disX(gen));
			position.y = static_cast<float>(disY(gen));
		} while (!startingArea->ContainsPoint(position));
	}
	else
	{
		// Position is specified as coordinates
		if (positionElement != nullptr)
		{
			positionElement->QueryFloatAttribute("x", &x);
			positionElement->QueryFloatAttribute("y", &y);
		}
		position = Vector2D(x, y);
	}

	// policy
	auto* policyElement = agentElement->FirstChildElement("Policy");
	int agentPolicyID = -1;
	
	// First check for explicit policy element
	if (policyElement)
	{
		policyElement->QueryIntAttribute("id", &agentPolicyID);
	}
	// Otherwise, try to use group's policy
	else if (group && group->policyID >= 0)
	{
		agentPolicyID = group->policyID;
	}
	else
	{
		std::cerr << "Error: Agent " << agentID << " needs a policy element or a group with policyID." << std::endl;
		return false;
	}
	
	auto policy = GetPolicy(agentPolicyID);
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

	Agent* agent = world_->AddAgent(position, settings, (agentID >= 0 ? (size_t)agentID : std::numeric_limits<size_t>::max()), startTime);

	// optional goal (either point-based or area)
	Vector2D goal = position;
	auto* goalElement = agentElement->FirstChildElement("goal");
	
	// Collect all goal elements (support for sequential goals)
	std::vector<Vector2D> pointGoals;
	std::vector<std::string> areaGoals;
	
	for (auto* gelem = goalElement; gelem != nullptr; gelem = gelem->NextSiblingElement("goal"))
	{
		const char* goalType = gelem->Attribute("type");
		
		if (goalType == nullptr || std::string(goalType) == "point")
		{
			// Point-based goal
			float gx = 0, gy = 0;
			gelem->QueryFloatAttribute("x", &gx);
			gelem->QueryFloatAttribute("y", &gy);
			pointGoals.push_back(Vector2D(gx, gy));
		}
		else if (std::string(goalType) == "area")
		{
			// Area-based goal
			const char* areaAttr = gelem->Attribute("area");
			if (areaAttr != nullptr)
				areaGoals.push_back(std::string(areaAttr));
		}
	}
	
	// Determine target area from goal elements or group
	std::string targetAreaRef;
	if (!areaGoals.empty())
	{
		// Area-based goals from goal elements
		std::vector<size_t> targetAreaIDs;
		for (const auto& areaID : areaGoals)
		{
			const Polygon2D* targetArea = world_->GetAreaByID(areaID);
			if (targetArea != nullptr)
			{
				// Found by string ID - get its index
				const auto& allAreas = world_->GetAreas();
				for (size_t i = 0; i < allAreas.size(); ++i)
				{
					if (&allAreas[i] == targetArea)
					{
						targetAreaIDs.push_back(i);
						break;
					}
				}
			}
			else
			{
				// Try to interpret as numeric index
				try
				{
					size_t idx = std::stoul(areaID);
					if (idx < world_->GetAreas().size())
						targetAreaIDs.push_back(idx);
					else
						std::cerr << "Warning: Agent " << agentID << " targets non-existent area " << areaID << "." << std::endl;
				}
				catch (const std::exception& e)
				{
					std::cerr << "Warning: Agent " << agentID << " has invalid area reference '" << areaID << "': " << e.what() << std::endl;
				}
			}
		}
		
		if (!targetAreaIDs.empty())
		{
			if (targetAreaIDs.size() == 1)
			{
				agent->setTargetAreaID(targetAreaIDs[0]);
			}
			else
			{
				agent->setTargetAreaIDs(targetAreaIDs);
			}
		}
	}
	// Check for group's target area if no goal elements specified
	else if (goalElement == nullptr && group && !group->targetAreaID.empty())
	{
		targetAreaRef = group->targetAreaID;
		
		const Polygon2D* targetArea = world_->GetAreaByID(targetAreaRef);
		if (targetArea != nullptr)
		{
			const auto& allAreas = world_->GetAreas();
			for (size_t i = 0; i < allAreas.size(); ++i)
			{
				if (&allAreas[i] == targetArea)
				{
					agent->setTargetAreaID(i);
					break;
				}
			}
		}
		else
		{
			try
			{
				size_t targetAreaID = std::stoul(targetAreaRef);
				if (targetAreaID < world_->GetAreas().size())
				{
					agent->setTargetAreaID(targetAreaID);
				}
				else
				{
					std::cerr << "Warning: Agent " << agentID << " targets non-existent area " << targetAreaRef << "." << std::endl;
				}
			}
			catch (const std::exception& e)
			{
				std::cerr << "Warning: Agent " << agentID << " has invalid area reference '" << targetAreaRef << "': " << e.what() << std::endl;
			}
		}
	}
	// Apply point-based goals if any
	else if (!pointGoals.empty())
	{
		if (pointGoals.size() == 1)
		{
			agent->setGoal(pointGoals[0]);
		}
		else
		{
			agent->setGoals(pointGoals);
		}
	}
	else if (goalElement == nullptr && targetAreaRef.empty())
	{
		std::cerr << "Warning: Agent " << agentID << " has no goal element and no group targetArea." << std::endl;
		std::cerr << "This agent will not move." << std::endl;
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadAreasBlock_ExternallyOrNot(const tinyxml2::XMLElement* xmlBlock, const std::string& fileFolder)
{
	const char* externalFilename = xmlBlock->Attribute("file");

	if (externalFilename != nullptr)
	{
		tinyxml2::XMLDocument externalDoc;
		if (externalDoc.LoadFile((fileFolder + externalFilename).c_str()) != tinyxml2::XML_SUCCESS)
		{
			std::cerr << "Could not load or parse Areas XML file at " << (fileFolder + externalFilename) << "." << std::endl
				<< "Please check this file location, or place your Areas in the main XML file itself." << std::endl;
			return false;
		}

		return FromConfigFile_loadAreasBlock(externalDoc.FirstChildElement("Areas"));
	}

	return FromConfigFile_loadAreasBlock(xmlBlock);
}

bool CrowdSimulator::FromConfigFile_loadAreasBlock(const tinyxml2::XMLElement* xmlBlock)
{
	if (xmlBlock == nullptr)
		return true;  // Areas block is optional

	for (auto element = xmlBlock->FirstChildElement("Area"); element != nullptr; element = element->NextSiblingElement("Area"))
	{
		if (!FromConfigFile_loadSingleArea(element))
			return false;
	}

	return true;
}

bool CrowdSimulator::FromConfigFile_loadSingleArea(const tinyxml2::XMLElement* targetAreaElement)
{
	std::vector<Vector2D> points;

	auto* pointElement = targetAreaElement->FirstChildElement("Point");
	if (pointElement == nullptr)
	{
		std::cerr << "Error: Area has no points." << std::endl;
		return false;
	}

	float x = 0, y = 0;
	for (; pointElement != nullptr; pointElement = pointElement->NextSiblingElement("Point"))
	{
		pointElement->QueryFloatAttribute("x", &x);
		pointElement->QueryFloatAttribute("y", &y);
		points.push_back(Vector2D(x, y));
	}

	if (points.size() < 3)
	{
		std::cerr << "Warning: Area has " << points.size() << " points. Ignoring this area." << std::endl;
		return true;  // Skip this area but continue loading
	}

	// Check if area has an ID attribute
	const char* idAttr = targetAreaElement->Attribute("id");
	
	if (idAttr != nullptr)
	{
		// Add area with explicit ID
		size_t result = world_->AddArea(std::string(idAttr), points);
		if (result == std::numeric_limits<size_t>::max())
		{
			std::cerr << "Error: Failed to add area with ID '" << idAttr << "'." << std::endl;
			return false;
		}
	}
	else
	{
		// Add area without explicit ID (backward compatibility)
		world_->AddArea(points);
	}
	
	return true;
}

bool CrowdSimulator::FromConfigFile_loadSingleObstacle(const tinyxml2::XMLElement* obstacleElement)
{
	std::vector<Vector2D> points;

	// load coordinates
	auto* pointElement = obstacleElement->FirstChildElement("Point");
	while (pointElement != nullptr)
	{
		float x, y;
		pointElement->QueryFloatAttribute("x", &x);
		pointElement->QueryFloatAttribute("y", &y);
		pointElement = pointElement->NextSiblingElement("Point");
		points.push_back(Vector2D(x, y));
	}

	// add obstacle to world
	world_->AddObstacle(points);
	return true;
}

CrowdSimulator* CrowdSimulator::FromConfigFile(const std::string& filename)
{
	std::setlocale(LC_NUMERIC, "en_US.UTF-8");

	// Parse the XML into the property tree.
	// If the path cannot be resolved, an exception is thrown.
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.data());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Error: Could not load or parse XML file at " << filename << std::endl;
		return nullptr;
	}

	const std::string& fileFolder = getFolder(filename);

	// --- Check if this is a "main" config file that refers to another config file.

	tinyxml2::XMLElement* simConfigPathElement = doc.FirstChildElement("configPath");
	if (simConfigPathElement != nullptr)
	{
		// Location of the config file should be relative to the location of the *main* config file.
		// Check if the main config file lies in a subfolder.
		return CrowdSimulator::FromConfigFile(fileFolder + simConfigPathElement->Attribute("path"));
	}

	// --- Otherwise, we assume that this is a "regular" config file that contains the simulation itself.

	tinyxml2::XMLElement* simulationElement = doc.FirstChildElement("Simulation");
	if (simulationElement == nullptr)
	{
		std::cerr << "Error: No main Simulation element in the XML file" << std::endl;
		return nullptr;
	}

	CrowdSimulator* crowdsimulator = new CrowdSimulator();
	crowdsimulator->scenarioFilename_ = filename;

	//
	// --- Read the world parameters
	//

	tinyxml2::XMLElement* worldElement = simulationElement->FirstChildElement("World");
	if (worldElement == nullptr)
	{
		std::cerr << "Error: No World element in the XML file" << std::endl;
		delete crowdsimulator;
		return nullptr;
	}
	if (!crowdsimulator->FromConfigFile_loadWorld(worldElement))
	{
		std::cerr << "Error: Failed to load the world from the XML file" << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	//
	// --- Read the simulation parameters
	//

	// the length of a simulation step
	float delta_time = -1;
	simulationElement->QueryFloatAttribute("delta_time", &delta_time);
	if (delta_time <= 0)
	{
		std::cerr << "Error: No valid value for delta_time found in the XML file." << std::endl
			<< "This attribute of Simulation is mandatory and should be positive." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}
	crowdsimulator->GetWorld()->SetDeltaTime(delta_time);

	// the total simulation time (optional)
	float end_time = -1;
	simulationElement->QueryFloatAttribute("end_time", &crowdsimulator->end_time_);

	//
	// --- Read policies
	//

	// read the block with all policies
	tinyxml2::XMLElement* policiesElement = simulationElement->FirstChildElement("Policies");
	if (policiesElement != nullptr && !crowdsimulator->FromConfigFile_loadPoliciesBlock_ExternallyOrNot(policiesElement, fileFolder))
	{
		std::cerr << "Error while loading policies. The simulation cannot be loaded." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	// if there are no policies at this point, print an error, and stop loading
	if (!crowdsimulator->HasPolicies())
	{
		std::cerr
			<< "Error: Failed to load any policies for the simulation." << std::endl
			<< "A simulation needs a Policy block with at least one valid Policy element." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	// 
	// --- Read obstacles
	//

	// read the block with all obstacles
	tinyxml2::XMLElement* obstaclesElement = worldElement->FirstChildElement("Obstacles");
	if (obstaclesElement != nullptr && !crowdsimulator->FromConfigFile_loadObstaclesBlock_ExternallyOrNot(obstaclesElement, fileFolder))
	{
		std::cerr << "Error while loading obstacles. The simulation cannot be loaded." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	// 
	// --- Read areas (BEFORE groups and agents, so they can reference them)
	//

	// read the block with all areas
	tinyxml2::XMLElement* targetAreasElement = worldElement->FirstChildElement("Areas");
	if (targetAreasElement != nullptr && !crowdsimulator->FromConfigFile_loadAreasBlock_ExternallyOrNot(targetAreasElement, fileFolder))
	{
		std::cerr << "Error while loading areas. The simulation cannot be loaded." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	// 
	// --- Read groups (AFTER areas, BEFORE agents)
	//

	// read the block with all groups (optional)
	tinyxml2::XMLElement* groupsElement = simulationElement->FirstChildElement("Groups");
	if (groupsElement != nullptr && !crowdsimulator->FromConfigFile_loadGroupsBlock_ExternallyOrNot(groupsElement, fileFolder))
	{
		std::cerr << "Error while loading groups. The simulation cannot be loaded." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	//
	// --- Read agents (AFTER areas and groups, so they can reference them)
	//

	// read the block with all agents
	tinyxml2::XMLElement* agentsElement = simulationElement->FirstChildElement("Agents");
	if (agentsElement != nullptr && !crowdsimulator->FromConfigFile_loadAgentsBlock_ExternallyOrNot(agentsElement, fileFolder))
	{
		std::cerr << "Error while loading agents. The simulation cannot be loaded." << std::endl;
		delete crowdsimulator;
		return nullptr;
	}

	// if there are no agents at this point, print a warning (but not an error, because an empty crowd is allowed)
	if (crowdsimulator->GetWorld()->GetAgents().empty())
	{
		std::cerr << "Warning: Failed to load any agents for the simulation." << std::endl
			<< "The simulation will start without agents." << std::endl;
	}

	return crowdsimulator;
}

#pragma endregion

bool CrowdSimulator::AddPolicy(int id, Policy* policy)
{
	// if a policy with this ID already existed, don't add the policy
	if (policies_.find(id) != policies_.end())
		return false;

	// store the policy
	policies_[id] = policy;
	return true;
}

Policy* CrowdSimulator::GetPolicy(int id)
{
	auto findIt = policies_.find(id);
	if (findIt == policies_.end())
		return nullptr;
	return findIt->second;
}

Policy* CrowdSimulator::LoadPolicyFromFile(const std::string& filename)
{
	// load XML file
	tinyxml2::XMLDocument doc;
	doc.LoadFile(filename.c_str());
	if (doc.ErrorID() != 0)
	{
		std::cerr << "Could not load or parse Policies XML file at " << filename << "." << std::endl;
		return nullptr;
	}

	auto* policiesElement = doc.FirstChildElement("Policies");
	if (!policiesElement)
	{
		std::cerr << "Error: Policies XML file " << filename << " does not contain a Policies element." << std::endl;
		return nullptr;
	}

	auto* policyElement = policiesElement->FirstChildElement("Policy");
	if (!policyElement)
	{
		std::cerr << "Error: Policies XML file " << filename << " does not contain any Policy elements." << std::endl;
		return nullptr;
	}

	int policyID = 0;
	policyElement->QueryIntAttribute("id", &policyID);
	int assignedID = policyID;
	while (policies_.find(assignedID) != policies_.end())
		assignedID++;

	// Optimization method
	auto methodName = policyElement->Attribute("OptimizationMethod");
	Policy::OptimizationMethod method;
	if (!Policy::OptimizationMethodFromString(methodName == nullptr ? "" : methodName, method))
	{
		std::cerr << "Error in Policy from " << filename << ": Optimization method invalid." << std::endl;
		return nullptr;
	}

	// Sampling parameters
	SamplingParameters params;
	if (method == Policy::OptimizationMethod::SAMPLING)
	{
		policyElement->QueryAttribute("SamplingAngle", &params.angle);
		policyElement->QueryAttribute("SpeedSamples", &params.speedSamples);
		policyElement->QueryAttribute("AngleSamples", &params.angleSamples);
		policyElement->QueryAttribute("RandomSamples", &params.randomSamples);
		policyElement->QueryBoolAttribute("IncludeBaseAsSample", &params.includeBaseAsSample);

		const char * res = policyElement->Attribute("SamplingType");
		if (res != nullptr && !SamplingParameters::TypeFromString(res, params.type))
			std::cerr << "Policy from " << filename << ": sampling type invalid, using default (regular)." << std::endl;

		res = policyElement->Attribute("SamplingBase");
		if (res != nullptr && !SamplingParameters::BaseFromString(res, params.base))
			std::cerr << "Policy from " << filename << ": sampling base invalid, using default (zero)." << std::endl;

		res = policyElement->Attribute("SamplingBaseDirection");
		if (res != nullptr && !SamplingParameters::BaseDirectionFromString(res, params.baseDirection))
			std::cerr << "Policy from " << filename << ": sampling base direction invalid, using default (current velocity)." << std::endl;

		res = policyElement->Attribute("SamplingRadius");
		if (res != nullptr && !SamplingParameters::RadiusFromString(res, params.radius))
			std::cerr << "Policy from " << filename << ": sampling radius type invalid, using default (preferred speed)." << std::endl;
	}

	// Create the policy
	Policy* pl = new Policy(method, params);

	// Optional parameters
	float relaxationTime = 0;
	if (policyElement->QueryFloatAttribute("RelaxationTime", &relaxationTime) == tinyxml2::XMLError::XML_SUCCESS)
		pl->setRelaxationTime(relaxationTime);

	float contactForceScale = 0;
	if (policyElement->QueryFloatAttribute("ContactForceScale", &contactForceScale) == tinyxml2::XMLError::XML_SUCCESS)
		pl->setContactForceScale(contactForceScale);

	// Cost functions
	auto* funcElement = policyElement->FirstChildElement("costfunction");
	while (funcElement != nullptr)
	{
		const auto& costFunctionName = funcElement->Attribute("name");
		CostFunction* costFunction = CostFunctionFactory::CreateCostFunction(costFunctionName);
		if (costFunction != nullptr)
			pl->AddCostFunction(costFunction, CostFunctionParameters(funcElement));

		funcElement = funcElement->NextSiblingElement();
	}

	if (pl->GetNumberOfCostFunctions() == 0)
	{
		std::cerr << "Error: Policy from " << filename << " needs at least one cost function element." << std::endl;
		delete pl;
		return nullptr;
	}

	if (!AddPolicy(assignedID, pl))
	{
		std::cerr << "Error: Failed to add Policy from " << filename << " because its ID is already taken." << std::endl;
		delete pl;
		return nullptr;
	}

	return pl;
}
