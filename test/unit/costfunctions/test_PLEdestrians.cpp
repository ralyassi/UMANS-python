#include <gtest/gtest.h>
#include <Engine/CostFunctions/PLEdestrians.h>
#include <core/costFunctionFactory.h>

using namespace std;

TEST(PLEdestriansTest, GetName) {
    EXPECT_EQ(PLEdestrians::GetName(), "PLEdestrians");
}

TEST(PLEdestriansTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("PLEdestrians");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(PLEdestriansTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("PLEdestrians");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}
