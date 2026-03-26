#include <gtest/gtest.h>
#include <Engine/CostFunctions/RandomFunction.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>

using namespace std;

TEST(RandomFunctionTest, GetName) {
    EXPECT_EQ(RandomFunction::GetName(), "RandomFunction");
}

TEST(RandomFunctionTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("RandomFunction"));
    ASSERT_NE(costFunc.get(), nullptr);
}

TEST(RandomFunctionTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("RandomFunction"));
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
