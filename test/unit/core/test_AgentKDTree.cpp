// Tests for AgentKDTree

#include <gtest/gtest.h>
#include "core/AgentKDTree.h"
#include "core/worldInfinite.h"

TEST(AgentKDTreeTest, FindAllAgentsInRangeIgnoresAgent)
{
	WorldInfinite world;
	Agent::Settings settings;

	Agent* a0 = world.AddAgent(Vector2D(0.0f, 0.0f), settings, 0);
	Agent* a1 = world.AddAgent(Vector2D(1.0f, 0.0f), settings, 1);
	Agent* a2 = world.AddAgent(Vector2D(5.0f, 0.0f), settings, 2);

	const auto& agents = world.GetAgents();
	AgentKDTree tree(agents);

	const auto result = tree.FindAllAgentsInRange(Vector2D(0.0f, 0.0f), 2.0f, a0);
	ASSERT_EQ(result.size(), 1u);
	EXPECT_EQ(result[0], a1->getID());

	const auto resultNoIgnore = tree.FindAllAgentsInRange(Vector2D(0.0f, 0.0f), 2.0f, nullptr);
	ASSERT_EQ(resultNoIgnore.size(), 2u);
	EXPECT_TRUE((resultNoIgnore[0] == a0->getID() && resultNoIgnore[1] == a1->getID()) ||
				(resultNoIgnore[0] == a1->getID() && resultNoIgnore[1] == a0->getID()));
}

TEST(AgentKDTreeTest, FindKNearestAgentsRespectsKAndIgnore)
{
	WorldInfinite world;
	Agent::Settings settings;

	Agent* a0 = world.AddAgent(Vector2D(0.0f, 0.0f), settings, 0);
	Agent* a1 = world.AddAgent(Vector2D(1.0f, 0.0f), settings, 1);
	Agent* a2 = world.AddAgent(Vector2D(2.0f, 0.0f), settings, 2);

	const auto& agents = world.GetAgents();
	AgentKDTree tree(agents);

	const auto resultK0 = tree.FindKNearestAgents(Vector2D(0.0f, 0.0f), 0, nullptr);
	EXPECT_TRUE(resultK0.empty());

	const auto result = tree.FindKNearestAgents(Vector2D(0.0f, 0.0f), 1, a0);
	ASSERT_EQ(result.size(), 1u);
	EXPECT_EQ(result[0], a1->getID());

	const auto resultTwo = tree.FindKNearestAgents(Vector2D(0.0f, 0.0f), 2, a0);
	ASSERT_EQ(resultTwo.size(), 2u);
	EXPECT_EQ(resultTwo[0], a1->getID());
	EXPECT_EQ(resultTwo[1], a2->getID());
}
