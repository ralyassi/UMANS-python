#ifndef _COST_FUNCTION_FACTORY_H
#define _COST_FUNCTION_FACTORY_H

#include <memory>
#include <core/costFunction.h>
class CostFunctionFactory
{
public:
    CostFunctionFactory();
    ~CostFunctionFactory();
    static std::shared_ptr<CostFunction> CreateCostFunction(const std::string& name);
};

#endif

