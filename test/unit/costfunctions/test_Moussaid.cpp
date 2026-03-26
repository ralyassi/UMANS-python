#include <gtest/gtest.h>
#include <Engine/CostFunctions/Moussaid.h>
#include <core/costFunctionFactory.h>

using namespace std;

TEST(MoussaidTest, GetName) {
    EXPECT_EQ(Moussaid::GetName(), "Moussaid");
}

TEST(MoussaidTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Moussaid");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(MoussaidTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Moussaid");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
