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

	API_FUNCTION bool StartSimulation(const char* configFileName);

	API_FUNCTION bool GetSimulationTimeStep(float& result_dt);

	API_FUNCTION bool DoSimulationSteps(int nrSteps);

	API_FUNCTION bool GetAgentPositions(AgentData*& result_agentData, int& result_nrAgents);

	API_FUNCTION bool CleanUp();
}