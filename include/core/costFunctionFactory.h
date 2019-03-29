#ifndef _COST_FUNCTION_FACTORY_H
#define _COST_FUNCTION_FACTORY_H

#include <memory>
#include <core/costFunction.h>
#include <functional>
#include <map>
#include <string>

class CostFunctionFactory
{
public:
	
	typedef std::function < std::shared_ptr<CostFunction>() > Creator;
	typedef std::map<std::string, Creator> Registry;

    CostFunctionFactory();
    ~CostFunctionFactory();
    static std::shared_ptr<CostFunction> CreateCostFunction(const std::string& name);
	static void RegisterCostFunction(const std::string &name, Creator creator);

private:
	static Registry& GetRegistry();
};

template<typename Type>
std::shared_ptr<CostFunction> DefaultObjectCreator() {
	return std::make_shared<Type>();
}

class CostFunctionRegistrator {
public:
	CostFunctionRegistrator(const std::string &name, CostFunctionFactory::Creator creator);
};

#define REGISTER_COST_FUNCTION(classname) CostFunctionRegistrator g_##classname(classname::GetName(), DefaultObjectCreator<classname>);


#endif

