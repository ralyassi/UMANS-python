#include <gtest/gtest.h>
#include <Engine/CostFunctions/GoalReachingForce.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(GoalReachingForceTest, GetName) {
    EXPECT_EQ(GoalReachingForce::GetName(), "GoalReachingForce");
}

TEST(GoalReachingForceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("GoalReachingForce");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(GoalReachingForceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("GoalReachingForce");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
