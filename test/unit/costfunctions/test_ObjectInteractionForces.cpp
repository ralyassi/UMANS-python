#include <gtest/gtest.h>
#include <Engine/CostFunctions/ObjectInteractionForces.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>

using namespace std;

TEST(ObjectInteractionForcesTest, GetName) {
    EXPECT_EQ(ObjectInteractionForces::GetName(), "ObjectInteractionForces");
}

TEST(ObjectInteractionForcesTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(
        CostFunctionFactory::CreateCostFunction("ObjectInteractionForces"));
    ASSERT_NE(costFunc, nullptr);
}

TEST(ObjectInteractionForcesTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(
        CostFunctionFactory::CreateCostFunction("ObjectInteractionForces"));
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    ASSERT_NE(costFunc, nullptr);
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
