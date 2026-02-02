#include <gtest/gtest.h>
#include <core/costFunction.h>
#include <core/costFunctionFactory.h>

using namespace std;

class CostFunctionTest : public ::testing::Test {
protected:
    CostFunction* costFunc = nullptr;
    
    void SetUp() override {
        CostFunctionFactory::RegisterAllCostFunctions();
        // Use a concrete implementation: ORCA
        costFunc = CostFunctionFactory::CreateCostFunction("ORCA");
    }
    
    void TearDown() override {
        if (costFunc) {
            delete costFunc;
        }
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
        CostFunction* func = CostFunctionFactory::CreateCostFunction(name);
        if (func) {
            EXPECT_NO_THROW(func->parseParameters(element));
            delete func;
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
        CostFunction* func = CostFunctionFactory::CreateCostFunction(name);
        ASSERT_NE(func, nullptr) << "Cost function '" << name << "' should be registered";
        delete func;
    }
}

// Test that we can check if a cost function factory creates valid objects
TEST_F(CostFunctionTest, FactoryCreatesValidObjects) {
    CostFunction* func1 = CostFunctionFactory::CreateCostFunction("ORCA");
    CostFunction* func2 = CostFunctionFactory::CreateCostFunction("RVO");
    
    EXPECT_NE(func1, nullptr);
    EXPECT_NE(func2, nullptr);
    EXPECT_NE(func1, func2);  // Different instances
    
    delete func1;
    delete func2;
}

