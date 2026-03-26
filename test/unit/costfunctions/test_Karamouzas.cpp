#include <gtest/gtest.h>
#include <Engine/CostFunctions/Karamouzas.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

#include <memory>
#include <type_traits>

using namespace std;

TEST(KaramouzasTest, GetName) {
    EXPECT_EQ(Karamouzas::GetName(), "Karamouzas");
}

TEST(KaramouzasTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();

    using CostFuncRawPtr = decltype(CostFunctionFactory::CreateCostFunction("Karamouzas"));
    using CostFuncType = std::remove_pointer_t<CostFuncRawPtr>;
    std::unique_ptr<CostFuncType> costFunc(CostFunctionFactory::CreateCostFunction("Karamouzas"));

    ASSERT_NE(costFunc.get(), nullptr);
}

TEST(KaramouzasTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();

    using CostFuncRawPtr = decltype(CostFunctionFactory::CreateCostFunction("Karamouzas"));
    using CostFuncType = std::remove_pointer_t<CostFuncRawPtr>;
    std::unique_ptr<CostFuncType> costFunc(CostFunctionFactory::CreateCostFunction("Karamouzas"));
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}
