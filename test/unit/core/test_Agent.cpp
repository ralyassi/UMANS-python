#include <gtest/gtest.h>
#include <core/agent.h>
#include <core/worldInfinite.h>
#include <core/policy.h>

using namespace std;

class AgentTest : public ::testing::Test {
protected:
    void SetUp() override {
        world = make_unique<WorldInfinite>();
        
        // Create agent settings
        settings.radius_ = 0.5f;
        settings.preferred_speed_ = 1.4f;
        settings.max_speed_ = 2.0f;
        settings.max_acceleration_ = 5.0f;
        settings.policy_ = nullptr;
        settings.mass_ = 1.0f;
    }

    void TearDown() override {
        world.reset();
    }

    unique_ptr<WorldInfinite> world;
    Agent::Settings settings;
};

TEST_F(AgentTest, ConstructorSetsId) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 42);
    ASSERT_NE(agent, nullptr);
    EXPECT_EQ(agent->getID(), 42);
}

TEST_F(AgentTest, ConstructorAppliesSettings) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    EXPECT_FLOAT_EQ(agent->getRadius(), 0.5f);
    EXPECT_FLOAT_EQ(agent->getPreferredSpeed(), 1.4f);
    EXPECT_FLOAT_EQ(agent->getMaximumSpeed(), 2.0f);
    EXPECT_FLOAT_EQ(agent->getMaximumAcceleration(), 5.0f);
}

TEST_F(AgentTest, SetAndGetPosition) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    Vector2D pos(3.5f, 7.2f);
    agent->setPosition(pos);
    EXPECT_EQ(agent->getPosition(), pos);
}

TEST_F(AgentTest, SetAndGetGoal) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    Vector2D goal(10.0f, 10.0f);
    agent->setGoal(goal);
    EXPECT_EQ(agent->getGoal(), goal);
}

TEST_F(AgentTest, HasReachedGoalWhenClose) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    agent->setGoal(Vector2D(0.1f, 0.1f));  // Within radius
    EXPECT_TRUE(agent->hasReachedGoal());
}

TEST_F(AgentTest, HasNotReachedGoalWhenFar) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    agent->setGoal(Vector2D(10.0f, 10.0f));  // Far away
    EXPECT_FALSE(agent->hasReachedGoal());
}

TEST_F(AgentTest, ComputePreferredVelocityTowardsGoal) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    agent->setGoal(Vector2D(10.0f, 0));
    
    agent->ComputePreferredVelocity(world.get());
    Vector2D prefVel = agent->getPreferredVelocity();
    
    // Should be normalized direction * preferred speed
    EXPECT_FLOAT_EQ(prefVel.x, settings.preferred_speed_);
    EXPECT_FLOAT_EQ(prefVel.y, 0.0f);
}

TEST_F(AgentTest, ComputePreferredVelocityZeroAtGoal) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    agent->setGoal(Vector2D(0, 0));  // Already at goal
    
    agent->ComputePreferredVelocity(world.get());
    Vector2D prefVel = agent->getPreferredVelocity();
    
    EXPECT_TRUE(prefVel.isZero());
}

TEST_F(AgentTest, SetVelocityExternalApplication) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    Vector2D vel(1.5f, 2.5f);
    Vector2D viewDir(1.0f, 0.0f);
    
    agent->setVelocity_ExternalApplication(vel, viewDir);
    
    EXPECT_EQ(agent->getVelocity(), vel);
    EXPECT_EQ(agent->getViewingDirection(), viewDir);
}

TEST_F(AgentTest, ComputeRandomNumberInRange) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    for (int i = 0; i < 10; i++) {
        float random = agent->ComputeRandomNumber(0.0f, 1.0f);
        EXPECT_GE(random, 0.0f);
        EXPECT_LE(random, 1.0f);
    }
}

TEST_F(AgentTest, ComputeRandomNumberDifferentValues) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    float r1 = agent->ComputeRandomNumber(0.0f, 100.0f);
    float r2 = agent->ComputeRandomNumber(0.0f, 100.0f);
    
    // Very unlikely to be exactly equal
    EXPECT_NE(r1, r2);
}

TEST_F(AgentTest, UpdateVelocityAndPosition) {
    world->SetDeltaTime(0.1f);
    
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    agent->setPosition(Vector2D(0, 0));
    agent->setVelocity_ExternalApplication(Vector2D(1.0f, 0), Vector2D(1, 0));
    
    Vector2D initialPos = agent->getPosition();
    
    // Simulate update
    agent->UpdateVelocityAndPosition(world.get());
    
    Vector2D newPos = agent->getPosition();
    // Position should have changed due to velocity
    EXPECT_NE(initialPos, newPos);
}

TEST_F(AgentTest, GettersReturnCorrectValues) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    EXPECT_FLOAT_EQ(agent->getMass(), 1.0f);
}

TEST_F(AgentTest, SetMultipleGoals) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    vector<Vector2D> goals = {
        Vector2D(5, 0),
        Vector2D(5, 5),
        Vector2D(0, 5)
    };
    
    agent->setGoals(goals);
    
    // The agent should have the first goal
    EXPECT_EQ(agent->getGoal(), Vector2D(5, 0));
}

TEST_F(AgentTest, AdvanceToNextGoal) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    vector<Vector2D> goals = {
        Vector2D(5, 0),
        Vector2D(5, 5),
        Vector2D(0, 5)
    };
    
    agent->setGoals(goals);
    Vector2D firstGoal = agent->getGoal();
    
    // Advance to next goal
    agent->advanceToNextGoal();
    Vector2D secondGoal = agent->getGoal();
    
    // Goals should be different
    EXPECT_NE(firstGoal, secondGoal);
    EXPECT_EQ(secondGoal, Vector2D(5, 5));
}

TEST_F(AgentTest, GetRemainingGoals) {
    auto agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    ASSERT_NE(agent, nullptr);
    
    vector<Vector2D> goals = {
        Vector2D(5, 0),
        Vector2D(5, 5),
        Vector2D(0, 5)
    };
    
    agent->setGoals(goals);
    
    size_t remaining = agent->getRemainingGoals();
    EXPECT_EQ(remaining, 3);
}

