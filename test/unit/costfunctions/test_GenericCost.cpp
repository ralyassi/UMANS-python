#include <gtest/gtest.h>
#include <Engine/CostFunctions/GenericCost.h>
#include <core/costFunctionFactory.h>

using namespace std;

TEST(GenericCostTest, GetName) {
    EXPECT_EQ(GenericCost::GetName(), "Generic");
}

TEST(GenericCostTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Generic");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(GenericCostTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Generic");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
