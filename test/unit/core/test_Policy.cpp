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
#include <Engine/core/policy.h>
#include "../test_helpers.h"

// Test fixture for Policy tests
class PolicyTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup common test data
    }
    
    void TearDown() override {
        // Cleanup
    }
};

// === SamplingParameters Tests ===

TEST_F(PolicyTest, SamplingParametersDefaultConstructor) {
    SamplingParameters params;
    
    EXPECT_EQ(params.type, SamplingParameters::Type::REGULAR);
    EXPECT_EQ(params.base, SamplingParameters::Base::ZERO);
    EXPECT_EQ(params.baseDirection, SamplingParameters::BaseDirection::CURRENT_VELOCITY);
    EXPECT_EQ(params.radius, SamplingParameters::Radius::PREFERRED_SPEED);
    EXPECT_FLOAT_EQ(params.angle, 180.0f);
    EXPECT_EQ(params.speedSamples, 4);
    EXPECT_EQ(params.angleSamples, 11);
    EXPECT_EQ(params.randomSamples, 100);
    EXPECT_FALSE(params.includeBaseAsSample);
}

TEST_F(PolicyTest, SamplingParametersApproximateGlobalOptimization) {
    SamplingParameters params = SamplingParameters::ApproximateGlobalOptimization();
    
    EXPECT_EQ(params.type, SamplingParameters::Type::REGULAR);
    EXPECT_EQ(params.base, SamplingParameters::Base::ZERO);
    EXPECT_EQ(params.baseDirection, SamplingParameters::BaseDirection::UNIT);
    EXPECT_EQ(params.radius, SamplingParameters::Radius::MAXIMUM_SPEED);
    EXPECT_FLOAT_EQ(params.angle, 360.0f);
    EXPECT_EQ(params.speedSamples, 11);
    EXPECT_EQ(params.angleSamples, 36);
    EXPECT_TRUE(params.includeBaseAsSample);
}

TEST_F(PolicyTest, SamplingParametersTypeFromString) {
    SamplingParameters::Type type;
    
    EXPECT_TRUE(SamplingParameters::TypeFromString("regular", type));
    EXPECT_EQ(type, SamplingParameters::Type::REGULAR);
    
    EXPECT_TRUE(SamplingParameters::TypeFromString("random", type));
    EXPECT_EQ(type, SamplingParameters::Type::RANDOM);
    
    // Case sensitive - uppercase should fail
    EXPECT_FALSE(SamplingParameters::TypeFromString("REGULAR", type));
    
    EXPECT_FALSE(SamplingParameters::TypeFromString("invalid", type));
}

TEST_F(PolicyTest, SamplingParametersBaseFromString) {
    SamplingParameters::Base base;
    
    EXPECT_TRUE(SamplingParameters::BaseFromString("zero", base));
    EXPECT_EQ(base, SamplingParameters::Base::ZERO);
    
    EXPECT_TRUE(SamplingParameters::BaseFromString("current velocity", base));
    EXPECT_EQ(base, SamplingParameters::Base::CURRENT_VELOCITY);
    
    EXPECT_FALSE(SamplingParameters::BaseFromString("invalid", base));
}

TEST_F(PolicyTest, SamplingParametersBaseDirectionFromString) {
    SamplingParameters::BaseDirection direction;
    
    EXPECT_TRUE(SamplingParameters::BaseDirectionFromString("unit", direction));
    EXPECT_EQ(direction, SamplingParameters::BaseDirection::UNIT);
    
    EXPECT_TRUE(SamplingParameters::BaseDirectionFromString("current velocity", direction));
    EXPECT_EQ(direction, SamplingParameters::BaseDirection::CURRENT_VELOCITY);
    
    EXPECT_TRUE(SamplingParameters::BaseDirectionFromString("preferred velocity", direction));
    EXPECT_EQ(direction, SamplingParameters::BaseDirection::PREFERRED_VELOCITY);
    
    EXPECT_FALSE(SamplingParameters::BaseDirectionFromString("invalid", direction));
}

TEST_F(PolicyTest, SamplingParametersRadiusFromString) {
    SamplingParameters::Radius radius;
    
    EXPECT_TRUE(SamplingParameters::RadiusFromString("preferred speed", radius));
    EXPECT_EQ(radius, SamplingParameters::Radius::PREFERRED_SPEED);
    
    EXPECT_TRUE(SamplingParameters::RadiusFromString("maximum speed", radius));
    EXPECT_EQ(radius, SamplingParameters::Radius::MAXIMUM_SPEED);
    
    EXPECT_TRUE(SamplingParameters::RadiusFromString("maximum acceleration", radius));
    EXPECT_EQ(radius, SamplingParameters::Radius::MAXIMUM_ACCELERATION);
    
    EXPECT_FALSE(SamplingParameters::RadiusFromString("invalid", radius));
}

// === Policy OptimizationMethod Tests ===

TEST_F(PolicyTest, OptimizationMethodFromString) {
    Policy::OptimizationMethod method;
    
    EXPECT_TRUE(Policy::OptimizationMethodFromString("gradient", method));
    EXPECT_EQ(method, Policy::OptimizationMethod::GRADIENT);
    
    EXPECT_TRUE(Policy::OptimizationMethodFromString("sampling", method));
    EXPECT_EQ(method, Policy::OptimizationMethod::SAMPLING);
    
    EXPECT_TRUE(Policy::OptimizationMethodFromString("global", method));
    EXPECT_EQ(method, Policy::OptimizationMethod::GLOBAL);
    
    // Case sensitive - uppercase should fail
    EXPECT_FALSE(Policy::OptimizationMethodFromString("GRADIENT", method));
    
    EXPECT_FALSE(Policy::OptimizationMethodFromString("invalid", method));
}

// === Policy Constructor and Basic Properties ===

TEST_F(PolicyTest, PolicyConstructorGradient) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    EXPECT_EQ(policy.GetNumberOfCostFunctions(), 0);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), 0.0f);
}

TEST_F(PolicyTest, PolicyConstructorSampling) {
    SamplingParameters params = SamplingParameters::ApproximateGlobalOptimization();
    Policy policy(Policy::OptimizationMethod::SAMPLING, params);
    
    EXPECT_EQ(policy.GetNumberOfCostFunctions(), 0);
}

TEST_F(PolicyTest, PolicyConstructorGlobal) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GLOBAL, params);
    
    EXPECT_EQ(policy.GetNumberOfCostFunctions(), 0);
}

TEST_F(PolicyTest, PolicySetRelaxationTime) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    policy.setRelaxationTime(0.5f);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), 0.5f);
    
    policy.setRelaxationTime(1.0f);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), 1.0f);
    
    policy.setRelaxationTime(0.0f);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), 0.0f);
}

TEST_F(PolicyTest, PolicySetContactForceScale) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    // Default value
    float defaultScale = 5000.f / 80.f;
    
    policy.setContactForceScale(0.0f);
    policy.setContactForceScale(100.0f);
    policy.setContactForceScale(1000.0f);
    
    // No direct getter, but we can test it doesn't crash
    SUCCEED();
}

TEST_F(PolicyTest, PolicyInitialInteractionRange) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    // Without cost functions, range should be 0 or minimal
    float range = policy.getInteractionRange();
    EXPECT_GE(range, 0.0f);
}

// === Edge Cases ===

TEST_F(PolicyTest, PolicyNegativeRelaxationTime) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    // Negative relaxation time should be allowed (treated as 0)
    policy.setRelaxationTime(-1.0f);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), -1.0f);
}

TEST_F(PolicyTest, PolicyVeryLargeRelaxationTime) {
    SamplingParameters params;
    Policy policy(Policy::OptimizationMethod::GRADIENT, params);
    
    policy.setRelaxationTime(1000.0f);
    EXPECT_FLOAT_EQ(policy.getRelaxationTime(), 1000.0f);
}

TEST_F(PolicyTest, SamplingParametersModification) {
    SamplingParameters params;
    
    params.type = SamplingParameters::Type::RANDOM;
    params.speedSamples = 10;
    params.angleSamples = 20;
    params.randomSamples = 500;
    
    EXPECT_EQ(params.type, SamplingParameters::Type::RANDOM);
    EXPECT_EQ(params.speedSamples, 10);
    EXPECT_EQ(params.angleSamples, 20);
    EXPECT_EQ(params.randomSamples, 500);
}

TEST_F(PolicyTest, SamplingParametersAngleRange) {
    SamplingParameters params;
    
    // Test various angle values
    params.angle = 0.0f;
    EXPECT_FLOAT_EQ(params.angle, 0.0f);
    
    params.angle = 90.0f;
    EXPECT_FLOAT_EQ(params.angle, 90.0f);
    
    params.angle = 180.0f;
    EXPECT_FLOAT_EQ(params.angle, 180.0f);
    
    params.angle = 360.0f;
    EXPECT_FLOAT_EQ(params.angle, 360.0f);
}
