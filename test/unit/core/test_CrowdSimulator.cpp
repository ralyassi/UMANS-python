#include <gtest/gtest.h>
#include <core/crowdSimulator.h>
#include <core/worldBase.h>

#include <memory>

using namespace std;

class CrowdSimulatorTest : public ::testing::Test {
protected:
    // Use a simple valid scenario file path if available
    const string TEST_SCENARIO = "benchmark_scenario.xml";
};

// Test loading a valid scenario
TEST_F(CrowdSimulatorTest, LoadValidScenario) {
    std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(TEST_SCENARIO));
    EXPECT_NE(sim.get(), nullptr);
}

// Test loading a non-existent scenario
TEST_F(CrowdSimulatorTest, LoadNonExistentScenario) {
    std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile("non_existent_scenario_12345.xml"));
    EXPECT_EQ(sim.get(), nullptr);
}

// Test loading a scenario and get the filename
TEST_F(CrowdSimulatorTest, GetScenarioFilename) {
    std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(TEST_SCENARIO));
    if (sim) {
        // Filename should not be empty
        EXPECT_FALSE(sim->GetScenarioFilename().empty());
    }
}
