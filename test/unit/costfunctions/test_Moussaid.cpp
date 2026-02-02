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
