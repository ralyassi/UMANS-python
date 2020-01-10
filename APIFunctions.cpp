#define DLL_EXPORT

#include "APIFunctions.h"

#include <core/crowdSimulator.h>
#include <algorithm>
#include <omp.h>

extern "C" {

	CrowdSimulator* cs;
	AgentData* agentData;
	size_t agentDataSize;

	API_FUNCTION bool StartSimulation(const char* configFileName, int numberOfThreads)
	{
		omp_set_num_threads(numberOfThreads);

		// initialize a new crowd simulation; we'll fill it with the contents of the given config file
		cs = new CrowdSimulator(false);
		
		// try a Master config file first; if that doesn't work, try a regular one
		if (!cs->loadMasterConfigFile(std::string(configFileName)))
			cs->loadConfigFile(std::string(configFileName));

		cs->getWorld()->setNumberOfThreads(numberOfThreads);

		// prepare the agentData array
		agentDataSize = std::max((size_t)4, cs->getWorld()->getAgents().size() * 2);
		agentData = new AgentData[agentDataSize];

		return true;
	}

	API_FUNCTION bool GetSimulationTimeStep(float& result_dt)
	{
		if (cs == nullptr)
			return false;

		result_dt = cs->getWorld()->getDeltaTime();
		return true;
	}

	API_FUNCTION bool DoSimulationSteps(int nrSteps)
	{
		if (cs == nullptr)
			return false;

		cs->runWorld(nrSteps);
		return true;
	}

	API_FUNCTION bool GetAgentPositions(AgentData*& result_agentData, int& result_nrAgents)
	{
		if (cs == nullptr)
			return false;

		const auto& agents = cs->getWorld()->getAgents();

		// check if the AgentData array is large enough; resize it if necessary
		if (agents.size() > agentDataSize)
		{
			delete[] agentData; 
			agentDataSize *= 2;
			agentData = new AgentData[agentDataSize];
		}
		else if (agents.size() * 4 < agentDataSize)
		{
			delete[] agentData;
			agentDataSize /= 4;
			agentData = new AgentData[agentDataSize];
		}

		// fill the AgentData array with the current agent data
#pragma omp parallel for
		for (int i = 0; i < (int)agents.size(); ++i)
		{
			agentData[i].id = (int)agents[i]->getID();
			agentData[i].x = agents[i]->getPosition().x();
			agentData[i].y = agents[i]->getPosition().y();
			agentData[i].view_x = agents[i]->getViewingDirection().x();
			agentData[i].view_y = agents[i]->getViewingDirection().y();
		}

		// store references to these results, for the client program to use
		result_agentData = agentData;
		result_nrAgents = (int)agents.size();

		return true;
	}

	API_FUNCTION bool SetAgentPositions(AgentData* agentData, int nrAgents)
	{
#pragma omp parallel for
		for (int i = 0; i < nrAgents; ++i)
		{
			auto agent = cs->getWorld()->getAgent(agentData[i].id);
			if (agent != nullptr)
			{
				// infer the agent's velocity
				Vector2D newPosition(agentData[i].x, agentData[i].y);
				const Vector2D& oldPosition = agent->getPosition();

				const Vector2D& velocity = (newPosition - oldPosition) / cs->getWorld()->getDeltaTime();

				// override the agent's position, velocity, and viewing direction
				agent->setPosition(newPosition);
				agent->setVelocity_ExternalApplication(velocity, Vector2D(agentData[i].view_x, agentData[i].view_y));
			}

		}
		return true;
	}

	API_FUNCTION bool AddAgent(float x, float y, float radius, float prefSpeed, float maxSpeed, float maxAcceleration, int policyID, int& result_id, int customID)
	{
		if (cs == nullptr)
			return false;

		// fill in the agent's settings
		AgentSettings settings;
		settings.radius_ = radius;
		settings.preferred_speed_ = prefSpeed;
		settings.max_speed_ = maxSpeed;
		settings.max_acceleration_ = maxAcceleration;
		settings.policy_ = cs->getWorld()->getPolicy(policyID);

		// try to add an agent
		auto agent = cs->getWorld()->addAgent(
			Vector2D(x, y), 
			settings,
			(customID >= 0 ? customID : std::numeric_limits<size_t>::max()));
		
		if (agent != nullptr)
		{
			// fill in the ID that the agent received
			result_id = (int)agent->getID();

			// set the agent's goal to its current position, so that it doesn't start moving
			agent->setGoal(agent->getPosition());
		}
			

		return (agent != nullptr);
	}

	API_FUNCTION bool RemoveAgent(int id)
	{
		if (cs == nullptr)
			return false;

		return cs->getWorld()->removeAgent(id);
	}

	API_FUNCTION bool SetAgentGoal(int id, float x, float y)
	{
		if (cs == nullptr)
			return false; 
		
		auto* agent = cs->getWorld()->getAgent(id);
		if (agent == nullptr)
			return false;
		
		agent->setGoal(Vector2D(x, y));
		return true;
	}

	API_FUNCTION bool CleanUp()
	{
		if (cs == nullptr)
			return false;

		delete cs;
		delete[] agentData;

		return true;
	}
}