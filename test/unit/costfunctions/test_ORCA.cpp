// Test file for ORCA cost function
// Tests the Optimal Reciprocal Collision Avoidance implementation

#include <gtest/gtest.h>
#include "Engine/CostFunctions/ORCA.h"
#include "Engine/core/costFunctionParameters.h"
#include "test/unit/test_helpers.h"
#include <memory>
#include <3rd-party/tinyxml/tinyxml2.h>

class ORCATest : public ::testing::Test {
protected:
    void SetUp() override {
        orca = std::make_unique<ORCA>();
    }

    std::unique_ptr<ORCA> orca;
};

// Test that the cost function can be instantiated
TEST_F(ORCATest, Instantiation) {
    ASSERT_NE(orca, nullptr);
}

// Test GetName
TEST_F(ORCATest, GetName) {
    std::string name = ORCA::GetName();
    EXPECT_FALSE(name.empty());
    EXPECT_EQ(name, "ORCA");
}

// Test that multiple instances can be created
TEST_F(ORCATest, MultipleInstances) {
    auto orca1 = std::make_unique<ORCA>();
    auto orca2 = std::make_unique<ORCA>();
    
    ASSERT_NE(orca1, nullptr);
    ASSERT_NE(orca2, nullptr);
}

// Test that the cost function can be destructed safely
TEST_F(ORCATest, Destruction) {
    {
        ORCA temp_orca;
        // Destructor will be called when temp_orca goes out of scope
    }
    // If we reach here, destruction succeeded
    SUCCEED();
}

// Test copy/move semantics by creating and destroying objects
TEST_F(ORCATest, ObjectLifecycle) {
    // Create in a scope
    {
        ORCA orca1;
        std::string name = ORCA::GetName();
        EXPECT_EQ(name, "ORCA");
    }
    
    // Create another one after the first is destroyed
    ORCA orca2;
    std::string name2 = ORCA::GetName();
    EXPECT_EQ(name2, "ORCA");
}

TEST_F(ORCATest, ParseParametersFromXmlSetsRange) {
    // Build a minimal XML element with attributes
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "12.5");
    element->SetAttribute("timeHorizon", "8.0");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(orca->parseParameters(params));
    EXPECT_NEAR(orca->GetRange(), 12.5f, TEST_EPSILON);
}

TEST_F(ORCATest, ParseParametersFromXmlIgnoresInvalidRange) {
    tinyxml2::XMLDocument doc;
    auto* element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "invalid");

    CostFunctionParameters params(element);

    EXPECT_NO_THROW(orca->parseParameters(params));
    EXPECT_NEAR(orca->GetRange(), 5.0f, TEST_EPSILON);
}


