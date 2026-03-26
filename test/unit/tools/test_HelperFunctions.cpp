// Tests for HelperFunctions

#include <gtest/gtest.h>
#include "tools/HelperFunctions.h"
#include <filesystem>

TEST(HelperFunctionsTest, SplitStringSkipsEmptyPartsExceptTrailing)
{
	const auto parts = HelperFunctions::SplitString("a,,b,", ',');
	ASSERT_EQ(parts.size(), 3u);
	EXPECT_EQ(parts[0], "a");
	EXPECT_EQ(parts[1], "b");
	EXPECT_EQ(parts[2], "");
}

TEST(HelperFunctionsTest, ParseNumbers)
{
	EXPECT_EQ(HelperFunctions::ParseInt("42"), 42);
	EXPECT_FLOAT_EQ(HelperFunctions::ParseFloat("3.5"), 3.5f);
	EXPECT_DOUBLE_EQ(HelperFunctions::ParseDouble("2.25"), 2.25);
}

TEST(HelperFunctionsTest, ParseBool)
{
	EXPECT_TRUE(HelperFunctions::ParseBool("true"));
	EXPECT_FALSE(HelperFunctions::ParseBool("false"));
	EXPECT_THROW(HelperFunctions::ParseBool("True"), std::string);
}

TEST(HelperFunctionsTest, ParseInvalidThrows)
{
	EXPECT_THROW(HelperFunctions::ParseInt("abc"), std::string);
	EXPECT_THROW(HelperFunctions::ParseFloat("abc"), std::string);
	EXPECT_THROW(HelperFunctions::ParseDouble("abc"), std::string);
}

TEST(HelperFunctionsTest, ToStringWithLeadingZeros)
{
	EXPECT_EQ(HelperFunctions::ToString(7), "7");
	EXPECT_EQ(HelperFunctions::ToStringWithLeadingZeros(7, 3), "007");
}

TEST(HelperFunctionsTest, Clamp)
{
	EXPECT_EQ(HelperFunctions::Clamp(5, 1, 10), 5);
	EXPECT_EQ(HelperFunctions::Clamp(-1, 0, 10), 0);
	EXPECT_EQ(HelperFunctions::Clamp(11, 0, 10), 10);
}

TEST(HelperFunctionsTest, DirectoryExistsAndCreate)
{
	const std::string baseDir = "umans_helper_test";
	const std::string nestedDir = baseDir + "/subdir";
	const std::string nestedDirWithSlash = nestedDir + "/";

	std::filesystem::remove_all(baseDir);

	EXPECT_FALSE(HelperFunctions::DirectoryExists(baseDir));
	EXPECT_TRUE(HelperFunctions::CreateDirectoryIfNonExistent(nestedDirWithSlash));
	EXPECT_TRUE(HelperFunctions::DirectoryExists(baseDir));
	EXPECT_TRUE(HelperFunctions::DirectoryExists(nestedDir));

	std::filesystem::remove_all(baseDir);
}
