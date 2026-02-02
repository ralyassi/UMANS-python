#include <gtest/gtest.h>
#include <Engine/CostFunctions/PowerLaw.h>
#include <core/costFunctionFactory.h>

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
