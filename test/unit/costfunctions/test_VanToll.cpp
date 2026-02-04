#include <gtest/gtest.h>
#include <Engine/CostFunctions/VanToll.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(VanTollTest, GetName) {
    EXPECT_EQ(VanToll::GetName(), "VanToll");
}

TEST(VanTollTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("VanToll");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(VanTollTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("VanToll");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
