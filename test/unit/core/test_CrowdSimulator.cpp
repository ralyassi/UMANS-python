#include <gtest/gtest.h>
#include <core/crowdSimulator.h>
#include <core/worldBase.h>

using namespace std;

class CrowdSimulatorTest : public ::testing::Test {
protected:
    // Use a simple valid scenario file path if available
    const string TEST_SCENARIO = "benchmark_scenario.xml";
};

// Test loading a valid scenario
TEST_F(CrowdSimulatorTest, LoadValidScenario) {
    auto sim = CrowdSimulator::FromConfigFile(TEST_SCENARIO);
    EXPECT_NE(sim, nullptr);
    if (sim) {
        delete sim;
    }
}

// Test loading a non-existent scenario
TEST_F(CrowdSimulatorTest, LoadNonExistentScenario) {
    auto sim = CrowdSimulator::FromConfigFile("non_existent_scenario_12345.xml");
    EXPECT_EQ(sim, nullptr);
}

// Test loading a scenario and get the filename
TEST_F(CrowdSimulatorTest, GetScenarioFilename) {
    auto sim = CrowdSimulator::FromConfigFile(TEST_SCENARIO);
    if (sim) {
        // Filename should not be empty
        EXPECT_FALSE(sim->GetScenarioFilename().empty());
        delete sim;
    }
}
