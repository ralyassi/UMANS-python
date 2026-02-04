// Tests for TrajectoryCSVWriter

#include <gtest/gtest.h>
#include "tools/TrajectoryCSVWriter.h"
#include <filesystem>
#include <fstream>

TEST(TrajectoryCSVWriterTest, WritesCsvOnFlush)
{
	const std::string outDir = "umans_csv_test";
	std::filesystem::remove_all(outDir);

	TrajectoryCSVWriter writer(false);
	ASSERT_TRUE(writer.SetOutputDirectory(outDir));

	AgentTrajectoryPoints data;
	data[1] = TrajectoryPoint(0.5, Vector2D(1.0f, 2.0f), Vector2D(0.0f, 1.0f));
	writer.AppendAgentData(data);
	ASSERT_TRUE(writer.Flush());

	const std::filesystem::path filePath = std::filesystem::path(outDir) / "output_1.csv";
	ASSERT_TRUE(std::filesystem::exists(filePath));

	std::ifstream in(filePath);
	std::string line;
	// Skip header line
	ASSERT_TRUE(std::getline(in, line));
	// Read data line
	ASSERT_TRUE(std::getline(in, line));
	EXPECT_NE(line.find("0.5"), std::string::npos) << "Line: " << line;

	std::filesystem::remove_all(outDir);
}

TEST(TrajectoryCSVWriterTest, WritesCsvWhenFlushImmediately)
{
	const std::string outDir = "umans_csv_test_immediate";
	std::filesystem::remove_all(outDir);

	TrajectoryCSVWriter writer(true);
	ASSERT_TRUE(writer.SetOutputDirectory(outDir));

	AgentTrajectoryPoints data;
	data[2] = TrajectoryPoint(1.0, Vector2D(3.0f, 4.0f), Vector2D(1.0f, 0.0f));
	writer.AppendAgentData(data);

	const std::filesystem::path filePath = std::filesystem::path(outDir) / "output_2.csv";
	ASSERT_TRUE(std::filesystem::exists(filePath));

	std::filesystem::remove_all(outDir);
}
