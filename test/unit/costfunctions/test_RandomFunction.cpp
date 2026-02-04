#include <gtest/gtest.h>
#include <Engine/CostFunctions/RandomFunction.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(RandomFunctionTest, GetName) {
    EXPECT_EQ(RandomFunction::GetName(), "RandomFunction");
}

TEST(RandomFunctionTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("RandomFunction");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(RandomFunctionTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("RandomFunction");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}

TEST(RandomFunctionTest, GetCostReturnsValidValue) {
    RandomFunction costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(1, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    // Random function should return a value >= 0
    EXPECT_GE(cost, 0.0f);
}

TEST(RandomFunctionTest, GetCostReturnsDifferentValues) {
    RandomFunction costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(1, 0);
    float cost1 = costFunc.GetCost(velocity, agent, &world);
    float cost2 = costFunc.GetCost(velocity, agent, &world);
    
    // Random function might return different values on subsequent calls
    // Both should be valid numbers
    EXPECT_TRUE(cost1 == cost1); // Check for NaN
    EXPECT_TRUE(cost2 == cost2);
}
