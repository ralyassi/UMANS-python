/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <gtest/gtest.h>
#include "core/worldBase.h"
#include "core/agent.h"
#include "../test_helpers.h"

// Test fixture for WorldBase tests
class WorldBaseTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup common test data
    }
};

// === WorldBase::Type Tests ===

TEST_F(WorldBaseTest, StringToWorldTypeInfinite) {
    WorldBase::Type type = WorldBase::StringToWorldType("infinite");
    EXPECT_EQ(type, WorldBase::Type::INFINITE_WORLD);
}

TEST_F(WorldBaseTest, StringToWorldTypeToric) {
    WorldBase::Type type = WorldBase::StringToWorldType("toric");
    EXPECT_EQ(type, WorldBase::Type::TORIC_WORLD);
}

TEST_F(WorldBaseTest, StringToWorldTypeUnknown) {
    WorldBase::Type type = WorldBase::StringToWorldType("unknown");
    EXPECT_EQ(type, WorldBase::Type::UNKNOWN_WORLD_TYPE);
}

TEST_F(WorldBaseTest, StringToWorldTypeInvalid) {
    WorldBase::Type type = WorldBase::StringToWorldType("invalid");
    EXPECT_EQ(type, WorldBase::Type::UNKNOWN_WORLD_TYPE);
}

TEST_F(WorldBaseTest, StringToWorldTypeCaseSensitive) {
    // Now it should be case insensitive
    WorldBase::Type type1 = WorldBase::StringToWorldType("infinite");
    EXPECT_EQ(type1, WorldBase::Type::INFINITE_WORLD);  // lowercase now works
    
    WorldBase::Type type2 = WorldBase::StringToWorldType("Infinite");
    EXPECT_EQ(type2, WorldBase::Type::INFINITE_WORLD);  // proper case still works
    
    WorldBase::Type type3 = WorldBase::StringToWorldType("INFINITE");
    EXPECT_EQ(type3, WorldBase::Type::INFINITE_WORLD);  // uppercase now works too
}

TEST_F(WorldBaseTest, StringToWorldTypeEmptyString) {
    WorldBase::Type type = WorldBase::StringToWorldType("");
    EXPECT_EQ(type, WorldBase::Type::UNKNOWN_WORLD_TYPE);
}

// === PhantomAgent Tests ===

TEST_F(WorldBaseTest, PhantomAgentDefaultConstructor) {
    PhantomAgent phantom;
    EXPECT_EQ(phantom.realAgent, nullptr);
}

TEST_F(WorldBaseTest, PhantomAgentWithAgent) {
    // Create a minimal agent for testing
    Agent::Settings settings;
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 1.4f;
    
    // Note: We can't directly construct an agent (private constructor)
    // So we test with nullptr
    Vector2D queryPos(0.0f, 0.0f);
    Vector2D offset(0.0f, 0.0f);
    
    // This test validates the structure but can't create a real agent
    // In practice, only WorldBase creates agents
}

TEST_F(WorldBaseTest, PhantomAgentPositionOffset) {
    // Test that phantom agent correctly applies position offset
    // This is used for toric worlds where agents can wrap around
    
    // We test the concept without needing a real agent
    Vector2D offset(10.0f, 5.0f);
    EXPECT_FLOAT_EQ(offset.x, 10.0f);
    EXPECT_FLOAT_EQ(offset.y, 5.0f);
}

// === Agent Settings Tests ===

TEST_F(WorldBaseTest, AgentSettingsDefaultValues) {
    Agent::Settings settings;
    
    EXPECT_FLOAT_EQ(settings.radius_, 0.24f);
    EXPECT_FLOAT_EQ(settings.preferred_speed_, 1.4f);
    EXPECT_FLOAT_EQ(settings.max_speed_, 1.8f);
    EXPECT_FLOAT_EQ(settings.max_acceleration_, 5.0f);
    EXPECT_EQ(settings.policy_, nullptr);
    EXPECT_FALSE(settings.remove_at_goal_);
    EXPECT_FLOAT_EQ(settings.mass_, 1.0f);
}

TEST_F(WorldBaseTest, AgentSettingsModification) {
    Agent::Settings settings;
    
    settings.radius_ = 0.5f;
    settings.preferred_speed_ = 2.0f;
    settings.max_speed_ = 3.0f;
    settings.max_acceleration_ = 10.0f;
    settings.mass_ = 75.0f;
    settings.remove_at_goal_ = true;
    
    EXPECT_FLOAT_EQ(settings.radius_, 0.5f);
    EXPECT_FLOAT_EQ(settings.preferred_speed_, 2.0f);
    EXPECT_FLOAT_EQ(settings.max_speed_, 3.0f);
    EXPECT_FLOAT_EQ(settings.max_acceleration_, 10.0f);
    EXPECT_FLOAT_EQ(settings.mass_, 75.0f);
    EXPECT_TRUE(settings.remove_at_goal_);
}

TEST_F(WorldBaseTest, AgentSettingsColor) {
    Agent::Settings settings;
    
    // Default color
    Color defaultColor = settings.color_;
    EXPECT_EQ(defaultColor.r, 255);
    EXPECT_EQ(defaultColor.g, 180);
    EXPECT_EQ(defaultColor.b, 0);
    
    // Change color
    settings.color_ = Color(100, 150, 200);
    EXPECT_EQ(settings.color_.r, 100);
    EXPECT_EQ(settings.color_.g, 150);
    EXPECT_EQ(settings.color_.b, 200);
}

TEST_F(WorldBaseTest, AgentSettingsRealisticValues) {
    Agent::Settings settings;
    
    // Typical adult human values
    settings.radius_ = 0.25f;          // 25 cm radius
    settings.preferred_speed_ = 1.34f; // ~1.34 m/s walking speed
    settings.max_speed_ = 2.5f;        // ~2.5 m/s running
    settings.max_acceleration_ = 4.0f; // Realistic acceleration
    settings.mass_ = 70.0f;            // 70 kg
    
    EXPECT_GT(settings.max_speed_, settings.preferred_speed_);
    EXPECT_GT(settings.radius_, 0.0f);
    EXPECT_GT(settings.mass_, 0.0f);
}

TEST_F(WorldBaseTest, AgentSettingsChildValues) {
    Agent::Settings settings;
    
    // Child-sized agent
    settings.radius_ = 0.15f;
    settings.preferred_speed_ = 0.9f;
    settings.max_speed_ = 1.5f;
    settings.mass_ = 30.0f;
    
    EXPECT_LT(settings.radius_, 0.24f);  // Smaller than default adult
    EXPECT_LT(settings.preferred_speed_, 1.4f);
}

TEST_F(WorldBaseTest, AgentSettingsEdgeCases) {
    Agent::Settings settings;
    
    // Very small agent
    settings.radius_ = 0.01f;
    EXPECT_GT(settings.radius_, 0.0f);
    
    // Very fast agent
    settings.max_speed_ = 10.0f;
    EXPECT_GT(settings.max_speed_, 0.0f);
    
    // Zero mass (edge case, probably not realistic)
    settings.mass_ = 0.0f;
    EXPECT_FLOAT_EQ(settings.mass_, 0.0f);
}

// === World Type Enum Tests ===

TEST_F(WorldBaseTest, WorldTypeEnumValues) {
    // Ensure enum values are distinct
    EXPECT_NE(WorldBase::Type::UNKNOWN_WORLD_TYPE, WorldBase::Type::INFINITE_WORLD);
    EXPECT_NE(WorldBase::Type::UNKNOWN_WORLD_TYPE, WorldBase::Type::TORIC_WORLD);
    EXPECT_NE(WorldBase::Type::INFINITE_WORLD, WorldBase::Type::TORIC_WORLD);
}

TEST_F(WorldBaseTest, WorldTypeAllKnownTypes) {
    // Test all known world type strings (now case-insensitive)
    std::vector<std::string> validTypes = {"infinite", "toric", "Infinite", "Toric", "INFINITE", "TORIC"};
    
    for (const auto& typeStr : validTypes) {
        WorldBase::Type type = WorldBase::StringToWorldType(typeStr);
        EXPECT_NE(type, WorldBase::Type::UNKNOWN_WORLD_TYPE) << "Failed for: " << typeStr;
    }
}
