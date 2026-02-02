// Test loading Policy and cost functions via XML + factory

#include <gtest/gtest.h>
#include "Engine/core/crowdSimulator.h"
#include "Engine/core/policy.h"
#include "test/unit/test_helpers.h"

#include <filesystem>
#include <fstream>
#include <memory>

TEST(PolicyFactoryXmlTest, LoadsPolicyAndCostFunctionFromXml)
{
	const std::string xml =
		"<Simulation delta_time=\"0.1\">\n"
		"  <World type=\"Infinite\"/>\n"
		"  <Policies>\n"
		"    <Policy id=\"1\" OptimizationMethod=\"gradient\" RelaxationTime=\"0.5\">\n"
		"      <costfunction name=\"ORCA\" range=\"4.0\" timeHorizon=\"5.0\"/>\n"
		"    </Policy>\n"
		"  </Policies>\n"
		"  <Agents>\n"
		"    <Agent id=\"0\">\n"
		"      <pos x=\"0\" y=\"0\"/>\n"
		"      <goal x=\"1\" y=\"0\"/>\n"
		"      <Policy id=\"1\"/>\n"
		"    </Agent>\n"
		"  </Agents>\n"
		"</Simulation>\n";

	const auto tempDir = std::filesystem::temp_directory_path();
	const auto filePath = tempDir / "umans_policy_factory_test.xml";

	{
		std::ofstream out(filePath);
		ASSERT_TRUE(out.good());
		out << xml;
	}

	std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(filePath.string()));
	ASSERT_NE(sim, nullptr);

	Policy* policy = sim->GetPolicy(1);
	ASSERT_NE(policy, nullptr);
	EXPECT_EQ(policy->GetNumberOfCostFunctions(), 1u);
	EXPECT_NEAR(policy->getInteractionRange(), 4.0f, TEST_EPSILON);

	std::error_code ec;
	std::filesystem::remove(filePath, ec);
}

TEST(PolicyFactoryXmlTest, FailsOnUnknownCostFunction)
{
	const std::string xml =
		"<Simulation delta_time=\"0.1\">\n"
		"  <World type=\"Infinite\"/>\n"
		"  <Policies>\n"
		"    <Policy id=\"1\" OptimizationMethod=\"gradient\">\n"
		"      <costfunction name=\"DoesNotExist\" range=\"4.0\"/>\n"
		"    </Policy>\n"
		"  </Policies>\n"
		"  <Agents>\n"
		"    <Agent id=\"0\">\n"
		"      <pos x=\"0\" y=\"0\"/>\n"
		"      <goal x=\"1\" y=\"0\"/>\n"
		"      <Policy id=\"1\"/>\n"
		"    </Agent>\n"
		"  </Agents>\n"
		"</Simulation>\n";

	const auto tempDir = std::filesystem::temp_directory_path();
	const auto filePath = tempDir / "umans_policy_factory_unknown_cf.xml";

	{
		std::ofstream out(filePath);
		ASSERT_TRUE(out.good());
		out << xml;
	}

	testing::internal::CaptureStderr();
	testing::internal::CaptureStdout();
	std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(filePath.string()));
	(void)testing::internal::GetCapturedStderr();
	(void)testing::internal::GetCapturedStdout();
	EXPECT_EQ(sim, nullptr);

	std::error_code ec;
	std::filesystem::remove(filePath, ec);
}

TEST(PolicyFactoryXmlTest, FailsOnUnknownOptimizationMethod)
{
	const std::string xml =
		"<Simulation delta_time=\"0.1\">\n"
		"  <World type=\"Infinite\"/>\n"
		"  <Policies>\n"
		"    <Policy id=\"1\" OptimizationMethod=\"unknown_method\">\n"
		"      <costfunction name=\"ORCA\" range=\"4.0\"/>\n"
		"    </Policy>\n"
		"  </Policies>\n"
		"  <Agents>\n"
		"    <Agent id=\"0\">\n"
		"      <pos x=\"0\" y=\"0\"/>\n"
		"      <goal x=\"1\" y=\"0\"/>\n"
		"      <Policy id=\"1\"/>\n"
		"    </Agent>\n"
		"  </Agents>\n"
		"</Simulation>\n";

	const auto tempDir = std::filesystem::temp_directory_path();
	const auto filePath = tempDir / "umans_policy_factory_unknown_method.xml";

	{
		std::ofstream out(filePath);
		ASSERT_TRUE(out.good());
		out << xml;
	}

	testing::internal::CaptureStderr();
	testing::internal::CaptureStdout();
	std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(filePath.string()));
	(void)testing::internal::GetCapturedStderr();
	(void)testing::internal::GetCapturedStdout();
	EXPECT_EQ(sim, nullptr);

	std::error_code ec;
	std::filesystem::remove(filePath, ec);
}

TEST(PolicyFactoryXmlTest, LoadsMultipleCostFunctionsAndUsesMaxRange)
{
	const std::string xml =
		"<Simulation delta_time=\"0.1\">\n"
		"  <World type=\"Infinite\"/>\n"
		"  <Policies>\n"
		"    <Policy id=\"1\" OptimizationMethod=\"gradient\">\n"
		"      <costfunction name=\"ORCA\" range=\"3.0\" timeHorizon=\"5.0\"/>\n"
		"      <costfunction name=\"RVO\" range=\"6.5\" w=\"1.0\"/>\n"
		"    </Policy>\n"
		"  </Policies>\n"
		"  <Agents>\n"
		"    <Agent id=\"0\">\n"
		"      <pos x=\"0\" y=\"0\"/>\n"
		"      <goal x=\"1\" y=\"0\"/>\n"
		"      <Policy id=\"1\"/>\n"
		"    </Agent>\n"
		"  </Agents>\n"
		"</Simulation>\n";

	const auto tempDir = std::filesystem::temp_directory_path();
	const auto filePath = tempDir / "umans_policy_factory_multi_cf.xml";

	{
		std::ofstream out(filePath);
		ASSERT_TRUE(out.good());
		out << xml;
	}

	std::unique_ptr<CrowdSimulator> sim(CrowdSimulator::FromConfigFile(filePath.string()));
	ASSERT_NE(sim, nullptr);

	Policy* policy = sim->GetPolicy(1);
	ASSERT_NE(policy, nullptr);
	EXPECT_EQ(policy->GetNumberOfCostFunctions(), 2u);
	EXPECT_NEAR(policy->getInteractionRange(), 6.5f, TEST_EPSILON);

	std::error_code ec;
	std::filesystem::remove(filePath, ec);
}
