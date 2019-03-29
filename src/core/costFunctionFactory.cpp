#include "core/costFunctionFactory.h"
#include <iostream>
CostFunctionFactory::CostFunctionFactory()
{
}


CostFunctionFactory::~CostFunctionFactory()
{
}

CostFunctionFactory::Registry& CostFunctionFactory::GetRegistry() {
	static Registry registry;
	return registry;
}

void CostFunctionFactory::RegisterCostFunction(const std::string &name, Creator creator) {
	Registry &registry = GetRegistry();
	if (registry.count(name) > 0) {
		std::cerr << "Error: cost function " << name << " has already been registered." << std::endl;
		return;
	}
	registry[name] = creator;
}

std::shared_ptr<CostFunction> 
    CostFunctionFactory::CreateCostFunction(const std::string& name) {
    
	Registry &registry = GetRegistry();
	if (registry.count(name) == 0) {
		std::cerr << "Error: cost function " << name << " does not exist, known cost functions: ";
		for (auto &elm : registry) {
			std::cerr << ", " << elm.first;
		}
		std::cerr << "." << std::endl;
		return nullptr;
	}

	return registry[name]();
}



CostFunctionRegistrator::CostFunctionRegistrator(const std::string &name, CostFunctionFactory::Creator creator) {
	CostFunctionFactory::RegisterCostFunction(name, creator);
}