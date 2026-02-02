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
