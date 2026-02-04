#include <gtest/gtest.h>
#include <Engine/CostFunctions/Paris.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <test/unit/test_helpers.h>

using namespace std;

TEST(ParisTest, GetName) {
    EXPECT_EQ(Paris::GetName(), "Paris");
}

TEST(ParisTest, FactoryCreation) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Paris");
    ASSERT_NE(costFunc, nullptr);
    delete costFunc;
}

TEST(ParisTest, ParseParameters) {
    CostFunctionFactory::RegisterAllCostFunctions();
    auto costFunc = CostFunctionFactory::CreateCostFunction("Paris");
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    EXPECT_NO_THROW(costFunc->parseParameters(element));
    delete costFunc;
}

TEST(ParisTest, GetCostWithNoNeighbors) {
    Paris costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(1, 0);
    float cost = costFunc.GetCost(velocity, agent, &world);
    
    EXPECT_GE(cost, 0.0f);
}

TEST(ParisTest, GetGradientWithNoNeighbors) {
    Paris costFunc;
    WorldInfinite world;
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.0f;
    auto agent = world.AddAgent(Vector2D(0, 0), settings, 1);
    
    Vector2D velocity(1, 0);
    Vector2D gradient = costFunc.GetGradient(velocity, agent, &world);
    
    EXPECT_TRUE(gradient.x == gradient.x);
    EXPECT_TRUE(gradient.y == gradient.y);
}
