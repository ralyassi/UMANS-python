#include <gtest/gtest.h>
#include <Engine/CostFunctions/FOEAvoidance.h>
#include <core/costFunctionFactory.h>

using namespace std;

TEST(FOEAvoidanceTest, GetName) {
    EXPECT_EQ(FOEAvoidance::GetName(), "FOEAvoidance");
}

TEST(FOEAvoidanceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(FOEAvoidanceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
