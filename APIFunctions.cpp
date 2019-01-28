#define DLL_EXPORT

#include "APIFunctions.h"

#include <core/crowdSimulator.h>
#include <algorithm>

extern "C" {

	CrowdSimulator* cs;
	AgentData* agentData;
	size_t agentDataSize;

	API_FUNCTION void StartSimulation(const char* configFileName)
	{
		// initialize a new crowd simulation with the given config file
		cs = new CrowdSimulator();
		cs->loadMasterConfigFile(std::string(configFileName));

		// prepare the agentData array
		agentDataSize = std::max((size_t)4, cs->getWorld()->getAgents().size() * 2);
		agentData = new AgentData[agentDataSize];
	}

	API_FUNCTION void DoSimulationSteps(int nrSteps)
	{
		if (cs != nullptr)
			cs->runWorld(nrSteps);
	}

	API_FUNCTION void GetAgentPositions(AgentData*& result_agentData, int& result_nrAgents)
	{
		if (cs == nullptr)
			return;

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
		int i = 0;
		for (const auto& agent : agents)
		{
			agentData[i].id = agent->getID();
			agentData[i].x = agent->getPosition().x();
			agentData[i].y = agent->getPosition().y();
			++i;
		}

		// store references to these results, for the client program to use
		result_agentData = agentData;
		result_nrAgents = (int)agents.size();
	}

	API_FUNCTION void CleanUp()
	{
		if (cs != nullptr)
			delete cs;

		delete[] agentData;
	}
}