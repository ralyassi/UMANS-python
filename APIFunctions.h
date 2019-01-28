#ifdef DLL_EXPORT
#define API_FUNCTION __declspec(dllexport) 
#else
#define API_FUNCTION __declspec(dllimport) 
#endif

extern "C" {
	struct AgentData
	{
		int id;
		float x;
		float y;
	};

	API_FUNCTION void StartSimulation(const char* configFileName);

	API_FUNCTION void DoSimulationSteps(int nrSteps);

	API_FUNCTION void GetAgentPositions(AgentData*& result_agentData, int& result_nrAgents);

	API_FUNCTION void CleanUp();
}