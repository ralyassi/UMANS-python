#include <gtest/gtest.h>
#include <Engine/CostFunctions/Paris.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>

using namespace std;

TEST(ParisTest, GetName) {
    EXPECT_EQ(Paris::GetName(), "Paris");
}

TEST(ParisTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("Paris"));
    ASSERT_NE(costFunc, nullptr);
}

TEST(ParisTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    std::unique_ptr<CostFunction> costFunc(CostFunctionFactory::CreateCostFunction("Paris"));
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
