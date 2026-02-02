// Test file for Social Forces Avoidance cost function
// Tests the Social Forces model implementation

#include <gtest/gtest.h>
#include "Engine/CostFunctions/SocialForcesAvoidance.h"
#include "Engine/core/costFunctionParameters.h"
#include "test/unit/test_helpers.h"
#include <memory>
#include <3rd-party/tinyxml/tinyxml2.h>

class SocialForcesAvoidanceTest : public ::testing::Test {
protected:
    void SetUp() override {
        socialForces = std::make_unique<SocialForcesAvoidance>();
    }

    std::unique_ptr<SocialForcesAvoidance> socialForces;
};

// Test that the cost function can be instantiated
TEST_F(SocialForcesAvoidanceTest, Instantiation) {
    ASSERT_NE(socialForces, nullptr);
}

// Test GetName
TEST_F(SocialForcesAvoidanceTest, GetName) {
    std::string name = SocialForcesAvoidance::GetName();
    EXPECT_FALSE(name.empty());
    EXPECT_EQ(name, "SocialForcesAvoidance");
}

// Test that multiple instances can be created
TEST_F(SocialForcesAvoidanceTest, MultipleInstances) {
    auto sf1 = std::make_unique<SocialForcesAvoidance>();
    auto sf2 = std::make_unique<SocialForcesAvoidance>();

    ASSERT_NE(sf1, nullptr);
    ASSERT_NE(sf2, nullptr);
}

// Test that the cost function can be destructed safely
TEST_F(SocialForcesAvoidanceTest, Destruction) {
    {
        SocialForcesAvoidance temp_sf;
        // Destructor will be called when temp_sf goes out of scope
    }
    // If we reach here, destruction succeeded
    SUCCEED();
}

// Test object lifecycle
TEST_F(SocialForcesAvoidanceTest, ObjectLifecycle) {
    {
        SocialForcesAvoidance sf1;
        std::string name = SocialForcesAvoidance::GetName();
        EXPECT_EQ(name, "SocialForcesAvoidance");
    }

    SocialForcesAvoidance sf2;
    std::string name2 = SocialForcesAvoidance::GetName();
    EXPECT_EQ(name2, "SocialForcesAvoidance");
}

TEST_F(SocialForcesAvoidanceTest, ParseParametersFromXmlSetsRange) {
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "9.0");
    element->SetAttribute("dt", "1.5");
    element->SetAttribute("V0", "3.0");
    element->SetAttribute("sigma", "0.5");
    element->SetAttribute("U0", "12.0");
    element->SetAttribute("R", "0.4");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(socialForces->parseParameters(params));
    EXPECT_NEAR(socialForces->GetRange(), 9.0f, TEST_EPSILON);
}

TEST_F(SocialForcesAvoidanceTest, ParseParametersFromXmlIgnoresInvalidRange) {
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "invalid");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(socialForces->parseParameters(params));
    EXPECT_NEAR(socialForces->GetRange(), 5.0f, TEST_EPSILON);
}

