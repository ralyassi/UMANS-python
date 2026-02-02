// Test file for RVO cost function
// Tests the Reciprocal Velocity Obstacles implementation

#include <gtest/gtest.h>
#include "Engine/CostFunctions/RVO.h"
#include "Engine/core/costFunctionParameters.h"
#include "test/unit/test_helpers.h"
#include <memory>
#include <3rd-party/tinyxml/tinyxml2.h>

class RVOTest : public ::testing::Test {
protected:
    void SetUp() override {
        rvo = std::make_unique<RVO>();
    }

    std::unique_ptr<RVO> rvo;
};

// Test that the cost function can be instantiated
TEST_F(RVOTest, Instantiation) {
    ASSERT_NE(rvo, nullptr);
}

// Test GetName
TEST_F(RVOTest, GetName) {
    std::string name = RVO::GetName();
    EXPECT_FALSE(name.empty());
    EXPECT_EQ(name, "RVO");
}

// Test that multiple instances can be created
TEST_F(RVOTest, MultipleInstances) {
    auto rvo1 = std::make_unique<RVO>();
    auto rvo2 = std::make_unique<RVO>();

    ASSERT_NE(rvo1, nullptr);
    ASSERT_NE(rvo2, nullptr);
}

// Test that the cost function can be destructed safely
TEST_F(RVOTest, Destruction) {
    {
        RVO temp_rvo;
        // Destructor will be called when temp_rvo goes out of scope
    }
    // If we reach here, destruction succeeded
    SUCCEED();
}

// Test object lifecycle
TEST_F(RVOTest, ObjectLifecycle) {
    {
        RVO rvo1;
        std::string name = RVO::GetName();
        EXPECT_EQ(name, "RVO");
    }

    RVO rvo2;
    std::string name2 = RVO::GetName();
    EXPECT_EQ(name2, "RVO");
}

TEST_F(RVOTest, ParseParametersFromXmlSetsRange) {
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "7.25");
    element->SetAttribute("w", "2.0");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(rvo->parseParameters(params));
    EXPECT_NEAR(rvo->GetRange(), 7.25f, TEST_EPSILON);
}

TEST_F(RVOTest, ParseParametersFromXmlIgnoresInvalidRange) {
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "invalid");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(rvo->parseParameters(params));
    EXPECT_NEAR(rvo->GetRange(), 5.0f, TEST_EPSILON);
}

