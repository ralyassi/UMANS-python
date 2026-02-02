// Tests for WorldToric neighbor wrap-around

#include <gtest/gtest.h>
#include "core/worldToric.h"
#include "core/AgentKDTree.h"

class TestWorldToric : public WorldToric {
public:
	TestWorldToric(float width, float height) : WorldToric(width, height) {}
	void SetKDTree(AgentKDTree* tree) { agentKDTree = tree; }
};

TEST(WorldToricTest, WrapAroundNeighborQuery)
{
	TestWorldToric world(10.0f, 10.0f);
	Agent::Settings settings;

	Agent* a0 = world.AddAgent(Vector2D(4.9f, 0.0f), settings, 0);
	Agent* a1 = world.AddAgent(Vector2D(-4.9f, 0.0f), settings, 1);

	AgentKDTree* tree = new AgentKDTree(world.GetAgents());
	world.SetKDTree(tree);

	const auto neighbors = world.ComputeNeighbors(a0->getPosition(), 1.0f, a0);
	ASSERT_EQ(neighbors.first.size(), 1u);
	EXPECT_EQ(neighbors.first[0].realAgent->getID(), a1->getID());
}

TEST(WorldToricTest, ConstructorSetsSize) {
    WorldToric world(20.0f, 15.0f);
    EXPECT_FLOAT_EQ(world.GetWidth(), 20.0f);
    EXPECT_FLOAT_EQ(world.GetHeight(), 15.0f);
}

TEST(WorldToricTest, AddMultipleAgents) {
    TestWorldToric world(10.0f, 10.0f);
    
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world.AddAgent(Vector2D(0, 0), settings, 1);
    auto agent2 = world.AddAgent(Vector2D(1, 1), settings, 2);
    auto agent3 = world.AddAgent(Vector2D(-2, 3), settings, 3);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    ASSERT_NE(agent3, nullptr);
    EXPECT_EQ(world.GetAgents().size(), 3);
}

TEST(WorldToricTest, VerticalWrapAround) {
    TestWorldToric world(10.0f, 10.0f);
    Agent::Settings settings;
    
    // Agent near top edge
    Agent* a0 = world.AddAgent(Vector2D(0.0f, 4.9f), settings, 0);
    // Agent near bottom edge
    Agent* a1 = world.AddAgent(Vector2D(0.0f, -4.9f), settings, 1);
    
    AgentKDTree* tree = new AgentKDTree(world.GetAgents());
    world.SetKDTree(tree);
    
    // Should find neighbor through vertical wrap
    const auto neighbors = world.ComputeNeighbors(a0->getPosition(), 1.0f, a0);
    ASSERT_EQ(neighbors.first.size(), 1u);
    EXPECT_EQ(neighbors.first[0].realAgent->getID(), a1->getID());
}
