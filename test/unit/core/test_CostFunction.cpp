#include <gtest/gtest.h>
#include <core/costFunction.h>
#include <core/costFunctionFactory.h>
#include <core/worldInfinite.h>
#include <core/agent.h>
#include <core/policy.h>

#include <cmath>
#include <memory>

using namespace std;

class CostFunctionTest : public ::testing::Test {
protected:
    std::unique_ptr<CostFunction> costFunc;
    std::unique_ptr<WorldInfinite> world;
    Agent* agent = nullptr;
    
    void SetUp() override {
        CostFunctionFactory::RegisterAllCostFunctions();
        // Use a concrete implementation: ORCA
        costFunc.reset(CostFunctionFactory::CreateCostFunction("ORCA"));
        
        // Create a world for testing
        world = std::make_unique<WorldInfinite>();
        
        // Create an agent for testing
        Agent::Settings settings;
        settings.max_speed_ = 2.0f;
        settings.preferred_speed_ = 1.4f;
        settings.radius_ = 0.24f;
        settings.max_acceleration_ = 2.0f;
        agent = world->AddAgent(Vector2D(0, 0), settings, 1);
    }
};

// Test parseParameters
TEST_F(CostFunctionTest, ParseParametersWithEmptyXML) {
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    // Should not throw
    EXPECT_NO_THROW(costFunc->parseParameters(element));
}

// Test that all registered cost functions can be instantiated and parsed
TEST_F(CostFunctionTest, AllCostFunctionsCanParseEmptyParameters) {
    vector<string> costFunctionNames = {
        "ORCA", "RVO", "SocialForcesAvoidance", "Moussaid", 
        "Karamouzas", "PowerLaw", "Generic"
    };
    
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    
    for (const string& name : costFunctionNames) {
        std::unique_ptr<CostFunction> func(CostFunctionFactory::CreateCostFunction(name));
        if (func) {
            EXPECT_NO_THROW(func->parseParameters(element));
        }
    }
}

// Test that all cost functions are properly registered
TEST_F(CostFunctionTest, CostFunctionsAreRegistered) {
    vector<string> costFunctionNames = {
        "ORCA", "RVO", "SocialForcesAvoidance", "Moussaid", 
        "Karamouzas", "PowerLaw", "Generic"
    };
    
    for (const string& name : costFunctionNames) {
        std::unique_ptr<CostFunction> func(CostFunctionFactory::CreateCostFunction(name));
        ASSERT_NE(func, nullptr) << "Cost function '" << name << "' should be registered";
    }
}

// Test that we can check if a cost function factory creates valid objects
TEST_F(CostFunctionTest, FactoryCreatesValidObjects) {
    std::unique_ptr<CostFunction> func1(CostFunctionFactory::CreateCostFunction("ORCA"));
    std::unique_ptr<CostFunction> func2(CostFunctionFactory::CreateCostFunction("RVO"));
    
    EXPECT_NE(func1, nullptr);
    EXPECT_NE(func2, nullptr);
    EXPECT_NE(func1.get(), func2.get());  // Different instances
}

// Test GetGradient with numerical approximation
TEST_F(CostFunctionTest, GetGradientReturnsValidVector) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    Vector2D velocity(1, 0);
    Vector2D gradient = costFunc->GetGradient(velocity, agent, world.get());
    
    // Gradient should be a valid vector (not NaN or infinite)
    EXPECT_FALSE(std::isnan(gradient.x));
    EXPECT_FALSE(std::isnan(gradient.y));
    EXPECT_FALSE(std::isinf(gradient.x));
    EXPECT_FALSE(std::isinf(gradient.y));
}

// Test GetGradientFromCurrentVelocity
TEST_F(CostFunctionTest, GetGradientFromCurrentVelocityReturnsValidVector) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    Vector2D gradient = costFunc->GetGradientFromCurrentVelocity(agent, world.get());
    
    // Gradient should be a valid vector
    EXPECT_FALSE(std::isnan(gradient.x));
    EXPECT_FALSE(std::isnan(gradient.y));
    EXPECT_FALSE(std::isinf(gradient.x));
    EXPECT_FALSE(std::isinf(gradient.y));
}

// Test GetGlobalMinimum
TEST_F(CostFunctionTest, GetGlobalMinimumReturnsValidVelocity) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    agent->setGoal(Vector2D(10, 0));
    Vector2D optimalVelocity = costFunc->GetGlobalMinimum(agent, world.get());
    
    // Optimal velocity should be within reasonable bounds
    EXPECT_LE(optimalVelocity.magnitude(), agent->getMaximumSpeed());
    EXPECT_FALSE(std::isnan(optimalVelocity.x));
    EXPECT_FALSE(std::isnan(optimalVelocity.y));
}

// Test GetCost returns a valid number
TEST_F(CostFunctionTest, GetCostReturnsValidNumber) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    agent->setGoal(Vector2D(10, 0));
    Vector2D velocity(1, 0);
    
    float cost = costFunc->GetCost(velocity, agent, world.get());
    
    // Cost should be a valid number (not NaN or infinite)
    EXPECT_FALSE(std::isnan(cost));
    EXPECT_FALSE(std::isinf(cost));
}

// Test ApproximateGlobalMinimumBySampling with different sampling types
TEST_F(CostFunctionTest, ApproximateGlobalMinimumBySamplingRandom) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    agent->setGoal(Vector2D(10, 0));
    
    SamplingParameters params;
    params.type = SamplingParameters::Type::RANDOM;
    params.randomSamples = 50;
    params.base = SamplingParameters::Base::ZERO;
    params.radius = SamplingParameters::Radius::PREFERRED_SPEED;
    params.baseDirection = SamplingParameters::BaseDirection::PREFERRED_VELOCITY;
    params.angle = 360;
    
    CostFunctionList costFunctions = { { costFunc.get(), 1.0f } };
    
    Vector2D result = CostFunction::ApproximateGlobalMinimumBySampling(agent, world.get(), params, costFunctions);
    
    // Result should be a valid velocity
    EXPECT_FALSE(std::isnan(result.x));
    EXPECT_FALSE(std::isnan(result.y));
    EXPECT_LE(result.magnitude(), agent->getMaximumSpeed() * 1.5f);  // Allow some tolerance
}

// Test ApproximateGlobalMinimumBySampling with regular sampling
TEST_F(CostFunctionTest, ApproximateGlobalMinimumBySamplingRegular) {
    ASSERT_NE(agent, nullptr);
    ASSERT_NE(world, nullptr);
    
    agent->setGoal(Vector2D(10, 0));
    
    SamplingParameters params;
    params.type = SamplingParameters::Type::REGULAR;
    params.angleSamples = 10;
    params.speedSamples = 5;
    params.base = SamplingParameters::Base::CURRENT_VELOCITY;
    params.radius = SamplingParameters::Radius::MAXIMUM_SPEED;
    params.baseDirection = SamplingParameters::BaseDirection::PREFERRED_VELOCITY;
    params.angle = 180;
    params.includeBaseAsSample = true;
    
    CostFunctionList costFunctions = { { costFunc.get(), 1.0f } };
    
    Vector2D result = CostFunction::ApproximateGlobalMinimumBySampling(agent, world.get(), params, costFunctions);
    
    // Result should be a valid velocity
    EXPECT_FALSE(std::isnan(result.x));
    EXPECT_FALSE(std::isnan(result.y));
}

// Test parseParameters
TEST_F(CostFunctionTest, ParseParametersSetsRange) {
    tinyxml2::XMLDocument doc;
    auto element = doc.NewElement("CostFunction");
    element->SetAttribute("range", "10.0");
    
    costFunc->parseParameters(CostFunctionParameters(element));
    
    // Range should be set (we can't directly check it, but the function shouldn't crash)
    EXPECT_NO_THROW(costFunc->GetCost(Vector2D(0, 0), agent, world.get()));
}

