#include <gtest/gtest.h>
#include <Engine/CostFunctions/FOEAvoidance.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(FOEAvoidanceTest, GetName) {
    EXPECT_EQ(FOEAvoidance::GetName(), "FOEAvoidance");
}

TEST(FOEAvoidanceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(FOEAvoidanceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("FOEAvoidance");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}

TEST(FOEAvoidanceTest, GetCostWithZeroVelocity) {
    FOEAvoidance costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(0, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    EXPECT_EQ(cost, 0.0f);
}

TEST(FOEAvoidanceTest, GetCostWithNoNeighbors) {
    FOEAvoidance costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(1, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    EXPECT_GE(cost, 0.0f);
}

TEST(FOEAvoidanceTest, GetGradientWithZeroVelocity) {
    FOEAvoidance costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(0, 0);
    Vector2D gradient = costFunc.GetGradient(velocity, agent, &world);
    
    // Gradient should be zero or defined
    EXPECT_TRUE(gradient.x == gradient.x); // Check for NaN
    EXPECT_TRUE(gradient.y == gradient.y);
}
