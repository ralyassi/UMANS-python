#include <gtest/gtest.h>
#include <Engine/CostFunctions/GoalReachingForce.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>

using namespace std;

TEST(GoalReachingForceTest, GetName) {
    EXPECT_EQ(GoalReachingForce::GetName(), "GoalReachingForce");
}

TEST(GoalReachingForceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("GoalReachingForce"));
    ASSERT_NE(costFunc, nullptr);
}

TEST(GoalReachingForceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("GoalReachingForce"));
    ASSERT_NE(costFunc, nullptr);
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
