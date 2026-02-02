#include <gtest/gtest.h>
#include <Engine/CostFunctions/PowerLaw.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>

using namespace std;

TEST(PowerLawTest, GetName) {
    EXPECT_EQ(PowerLaw::GetName(), "PowerLaw");
}

TEST(PowerLawTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("PowerLaw");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(PowerLawTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("PowerLaw");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}

TEST(PowerLawTest, InstanceCreatedSuccessfully) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = dynamic_cast<PowerLaw*>(CostFunctionFactory::CreateCostFunction("PowerLaw"));
    ASSERT_NE(costFunc, nullptr);
    
    // Verify it's the correct type
    EXPECT_EQ(PowerLaw::GetName(), "PowerLaw");
    delete costFunc;
}
