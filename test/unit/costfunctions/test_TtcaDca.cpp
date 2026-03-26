#include <gtest/gtest.h>
#include <Engine/CostFunctions/TtcaDca.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>
#include <type_traits>

using namespace std;

TEST(TtcaDcaTest, GetName) {
    EXPECT_EQ(TtcaDca::GetName(), "TtcaDca");
}

TEST(TtcaDcaTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();

    auto* rawCostFunc = CostFunctionFactory::CreateCostFunction("TtcaDca");
    std::unique_ptr<std::remove_pointer_t<decltype(rawCostFunc)>> costFunc(rawCostFunc);

    ASSERT_NE(costFunc.get(), nullptr);
}

TEST(TtcaDcaTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();

    auto* rawCostFunc = CostFunctionFactory::CreateCostFunction("TtcaDca");
    std::unique_ptr<std::remove_pointer_t<decltype(rawCostFunc)>> costFunc(rawCostFunc);
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
