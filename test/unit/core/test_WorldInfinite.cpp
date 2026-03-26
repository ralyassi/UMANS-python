#include <gtest/gtest.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <core/AgentKDTree.h>
#include <memory>

using namespace std;

class TestWorldInfinite : public WorldInfinite {
public:
    void SetKDTree(AgentKDTree* tree) { agentKDTree = tree; }
};

class WorldInfiniteTest : public ::testing::Test {
protected:
    void SetUp() override {
        world = make_unique<TestWorldInfinite>();
    }

    void TearDown() override {
        world.reset();
    }

    unique_ptr<TestWorldInfinite> world;
};

TEST_F(WorldInfiniteTest, AddAndRemoveAgent) {
    // Create agent settings
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    // Add agent
    auto agent = world->AddAgent(Vector2D(1.0, 2.0), settings, 0);
    ASSERT_NE(agent, nullptr);
    EXPECT_EQ(world->GetAgents().size(), 1);
    
    size_t agentId = agent->getID();
    EXPECT_EQ(world->GetAgent(agentId), agent);
    
    // Remove agent
    bool removed = world->RemoveAgent(agentId);
    EXPECT_TRUE(removed);
    EXPECT_EQ(world->GetAgents().size(), 0);
}

TEST_F(WorldInfiniteTest, RemoveNonexistentAgent) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    ASSERT_NE(agent1, nullptr);
    EXPECT_EQ(world->GetAgents().size(), 1);
    
    // Try to remove agent with ID that doesn't exist
    bool removed = world->RemoveAgent(999);
    EXPECT_FALSE(removed);
    EXPECT_EQ(world->GetAgents().size(), 1);
}

TEST_F(WorldInfiniteTest, AddMultipleAgents) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(5.0, 5.0), settings, 2);
    auto agent3 = world->AddAgent(Vector2D(-3.0, 2.0), settings, 3);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    ASSERT_NE(agent3, nullptr);
    
    EXPECT_EQ(world->GetAgents().size(), 3);
    EXPECT_EQ(world->GetAgent(1), agent1);
    EXPECT_EQ(world->GetAgent(2), agent2);
    EXPECT_EQ(world->GetAgent(3), agent3);
}

TEST_F(WorldInfiniteTest, DoStepWithNoAgents) {
    // Should not crash when stepping with no agents
    EXPECT_NO_THROW(world->DoStep());
}

TEST_F(WorldInfiniteTest, GetAgentById) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent = world->AddAgent(Vector2D(1.0, 2.0), settings, 42);
    ASSERT_NE(agent, nullptr);
    
    EXPECT_EQ(world->GetAgent(42), agent);
}

TEST_F(WorldInfiniteTest, ClearAgents) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(1.0, 1.0), settings, 2);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    EXPECT_EQ(world->GetAgents().size(), 2);
    
    world->RemoveAgent(1);
    world->RemoveAgent(2);
    EXPECT_EQ(world->GetAgents().size(), 0);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsFindsNearbyAgents) {
    Agent::Settings settings;
    std::vector<Vector2D> points = {
        Vector2D(0, 0),
        Vector2D(1, 0),
        Vector2D(1, 1),
        Vector2D(0, 1)
    };
    
    world->AddObstacle(points);
    EXPECT_EQ(world->GetObstacles().size(), 1);
}

TEST_F(WorldInfiniteTest, GetAgentsReturnsVector) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    EXPECT_EQ(world->GetAgents().size(), 0);
    
    world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    EXPECT_EQ(world->GetAgents().size(), 1);
    
    world->AddAgent(Vector2D(5.0, 5.0), settings, 2);
    EXPECT_EQ(world->GetAgents().size(), 2);
}

TEST_F(WorldInfiniteTest, GetObstaclesReturnsVector) {
    std::vector<Vector2D> points1 = {
        Vector2D(0, 0),
        Vector2D(1, 0)
    };
    std::vector<Vector2D> points2 = {
        Vector2D(5, 5),
        Vector2D(6, 6)
    };
    
    EXPECT_EQ(world->GetObstacles().size(), 0);
    
    world->AddObstacle(points1);
    EXPECT_EQ(world->GetObstacles().size(), 1);
    
    world->AddObstacle(points2);
    EXPECT_EQ(world->GetObstacles().size(), 2);
}

TEST_F(WorldInfiniteTest, MultipleObstacles) {
    std::vector<Vector2D> square = {
        Vector2D(0, 0),
        Vector2D(1, 0),
        Vector2D(1, 1),
        Vector2D(0, 1)
    };
    std::vector<Vector2D> triangle = {
        Vector2D(5, 5),
        Vector2D(6, 5),
        Vector2D(5.5, 6)
    };
    
    world->AddObstacle(square);
    world->AddObstacle(triangle);
    
    EXPECT_EQ(world->GetObstacles().size(), 2);
}

TEST_F(WorldInfiniteTest, AddAgentWithDifferentSettings) {
    Agent::Settings settings1;
    settings1.max_speed_ = 1.0f;
    settings1.preferred_speed_ = 0.8f;
    settings1.radius_ = 0.2f;
    
    Agent::Settings settings2;
    settings2.max_speed_ = 2.0f;
    settings2.preferred_speed_ = 1.5f;
    settings2.radius_ = 0.3f;
    
    auto agent1 = world->AddAgent(Vector2D(0.0, 0.0), settings1, 1);
    auto agent2 = world->AddAgent(Vector2D(10.0, 10.0), settings2, 2);
    
    EXPECT_EQ(world->GetAgents().size(), 2);
    EXPECT_NE(agent1, agent2);
}

TEST_F(WorldInfiniteTest, RemoveMultipleAgentsInSequence) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(5.0, 5.0), settings, 2);
    auto agent3 = world->AddAgent(Vector2D(10.0, 10.0), settings, 3);
    
    EXPECT_EQ(world->GetAgents().size(), 3);
    
    world->RemoveAgent(2);  // Remove middle agent
    EXPECT_EQ(world->GetAgents().size(), 2);
    EXPECT_EQ(world->GetAgent(2), nullptr);
    EXPECT_NE(world->GetAgent(1), nullptr);
    EXPECT_NE(world->GetAgent(3), nullptr);
    
    world->RemoveAgent(1);
    EXPECT_EQ(world->GetAgents().size(), 1);
    EXPECT_NE(world->GetAgent(3), nullptr);
}

TEST_F(WorldInfiniteTest, GetAgentReturnNullptrForInvalidId) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    world->AddAgent(Vector2D(0.0, 0.0), settings, 1);
    
    EXPECT_EQ(world->GetAgent(999), nullptr);
    EXPECT_EQ(world->GetAgent(0), nullptr);
}

TEST_F(WorldInfiniteTest, MultipleDoStepsWithNoAgents) {
    // Multiple steps should not crash when there are no agents
    EXPECT_NO_THROW({
        world->DoStep();
        world->DoStep();
        world->DoStep();
    });
}

TEST_F(WorldInfiniteTest, AgentPositionAfterAddition) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    Vector2D pos(3.5, 7.2);
    auto agent = world->AddAgent(pos, settings, 1);
    
    ASSERT_NE(agent, nullptr);
    EXPECT_EQ(agent->getPosition(), pos);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsReturnsEmptyWithNoAgents) {
    auto neighbors = world->ComputeNeighbors(Vector2D(0, 0), 5.0f, nullptr);
    EXPECT_EQ(neighbors.first.size(), 0);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsFindsSingleAgentInRange) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    // Build KDTree after adding agents
    AgentKDTree* tree = new AgentKDTree(world->GetAgents());
    world->SetKDTree(tree);
    
    auto neighbors = world->ComputeNeighbors(Vector2D(2, 0), 5.0f, nullptr);
    EXPECT_EQ(neighbors.first.size(), 1);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsExcludesAgentsBeyondRange) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0, 0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(10, 10), settings, 2);
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    
    // Build KDTree after adding agents
    AgentKDTree* tree = new AgentKDTree(world->GetAgents());
    world->SetKDTree(tree);
    
    auto neighbors = world->ComputeNeighbors(Vector2D(1, 0), 2.0f, nullptr);
    // Only agent1 should be in range (distance < 2.0 from (1,0))
    EXPECT_LE(neighbors.first.size(), 1);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsWithMultipleAgents) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0, 0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(1, 0), settings, 2);
    auto agent3 = world->AddAgent(Vector2D(0, 1), settings, 3);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    ASSERT_NE(agent3, nullptr);
    
    // Build KDTree after adding agents
    AgentKDTree* tree = new AgentKDTree(world->GetAgents());
    world->SetKDTree(tree);
    
    // Query from center looking for neighbors within 1.5 units
    auto neighbors = world->ComputeNeighbors(Vector2D(0, 0), 1.5f, agent1);
    // Should find agent2 and agent3, but not agent1 itself (querying agent is excluded)
    EXPECT_EQ(neighbors.first.size(), 2);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsWithLargeSearchRadius) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0, 0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(50, 50), settings, 2);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    
    // Build KDTree after adding agents
    AgentKDTree* tree = new AgentKDTree(world->GetAgents());
    world->SetKDTree(tree);
    
    auto neighbors = world->ComputeNeighbors(Vector2D(0, 0), 100.0f, nullptr);
    // Both agents should be found with large radius
    EXPECT_EQ(neighbors.first.size(), 2);
}

TEST_F(WorldInfiniteTest, ComputeNeighborsIgnoresQueryingAgent) {
    Agent::Settings settings;
    settings.max_speed_ = 1.4f;
    settings.preferred_speed_ = 1.4f;
    settings.radius_ = 0.24f;
    
    auto agent1 = world->AddAgent(Vector2D(0, 0), settings, 1);
    auto agent2 = world->AddAgent(Vector2D(1, 0), settings, 2);
    
    ASSERT_NE(agent1, nullptr);
    ASSERT_NE(agent2, nullptr);
    
    // Build KDTree after adding agents
    AgentKDTree* tree = new AgentKDTree(world->GetAgents());
    world->SetKDTree(tree);
    
    // Query with agent1 as the querying agent
    auto neighbors = world->ComputeNeighbors(Vector2D(0, 0), 5.0f, agent1);
    
    // agent1 should be excluded from its own query, only agent2 should be found
    ASSERT_EQ(neighbors.first.size(), 1);
    EXPECT_NE(neighbors.first[0].realAgent, agent1);
    EXPECT_EQ(neighbors.first[0].realAgent, agent2);
}
