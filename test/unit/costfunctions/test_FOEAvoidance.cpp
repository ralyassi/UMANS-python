#include <gtest/gtest.h>
#include <Engine/CostFunctions/FOEAvoidance.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>
#include <type_traits>

using namespace std;

TEST(FOEAvoidanceTest, GetName) {
    EXPECT_EQ(FOEAvoidance::GetName(), "FOEAvoidance");
}

TEST(FOEAvoidanceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto* costFuncRaw = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    std::unique_ptr<std::remove_pointer_t<decltype(costFuncRaw)>> costFunc(costFuncRaw);

    ASSERT_NE(costFunc.get(), nullptr);
}

TEST(FOEAvoidanceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto* costFuncRaw = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    std::unique_ptr<std::remove_pointer_t<decltype(costFuncRaw)>> costFunc(costFuncRaw);
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
