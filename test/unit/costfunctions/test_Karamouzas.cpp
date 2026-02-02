#include <gtest/gtest.h>
#include <Engine/CostFunctions/Karamouzas.h>
#include <core/costFunctionFactory.h>

using namespace std;

TEST(KaramouzasTest, GetName) {
    EXPECT_EQ(Karamouzas::GetName(), "Karamouzas");
}

TEST(KaramouzasTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Karamouzas");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}
