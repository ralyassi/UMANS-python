#include <gtest/gtest.h>
#include <Engine/CostFunctions/TtcaDca.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(TtcaDcaTest, GetName) {
    EXPECT_EQ(TtcaDca::GetName(), "TtcaDca");
}

TEST(TtcaDcaTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("TtcaDca");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(TtcaDcaTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("TtcaDca");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
