/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#ifndef _COST_FUNCTION_FACTORY_H
#define _COST_FUNCTION_FACTORY_H

#include <core/costFunction.h>
#include <functional>
#include <map>
#include <string>
#include <iostream>

class CostFunctionFactory
{
public:
	typedef std::map<std::string, std::function<CostFunction*()>> Registry;

private:
	static Registry registry;

private:
	template<typename CostFunctionType> static void registerCostFunction()
	{
		const std::string& name = CostFunctionType::GetName();
		if (registry.count(name) > 0)
		{
			std::cerr << "Error: cost function " << name << " has already been registered." << std::endl;
			return;
		}
		registry[name] = [] { return new CostFunctionType(); };
	}

public:
	static void RegisterAllCostFunctions();

	static CostFunction* CreateCostFunction(const std::string& name)
	{
		if (registry.count(name) == 0)
		{
			std::cerr << "Error: cost function " << name << " does not exist. The following cost functions are known: ";
			for (auto &elm : registry)
				std::cerr << ", " << elm.first;
			std::cerr << "." << std::endl;
			return nullptr;
		}

		return registry[name]();
	}
};

#endif
