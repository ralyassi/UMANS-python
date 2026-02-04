#include <gtest/gtest.h>
#include <Engine/CostFunctions/GoalReachingForce.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(GoalReachingForceTest, GetName) {
    EXPECT_EQ(GoalReachingForce::GetName(), "GoalReachingForce");
}

TEST(GoalReachingForceTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("GoalReachingForce");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(GoalReachingForceTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("GoalReachingForce");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}

TEST(GoalReachingForceTest, GetCostTowardsGoal) {
    GoalReachingForce costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    agent->setGoal(Vector2D(10, 0));
    agent->ComputePreferredVelocity(&world);
    
    Vector2D velocity(1, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    EXPECT_GE(cost, 0.0f);
}

TEST(GoalReachingForceTest, GetCostAwayFromGoal) {
    GoalReachingForce costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    agent->setGoal(Vector2D(10, 0));
    agent->ComputePreferredVelocity(&world);
    
    Vector2D velocity(-1, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    EXPECT_GE(cost, 0.0f);
}
