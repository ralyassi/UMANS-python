/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nic�s Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

#ifndef _COST_FUNCTION_FACTORY_H
#define _COST_FUNCTION_FACTORY_H

#include <memory>
#include <core/costFunction.h>
#include <functional>
#include <map>
#include <string>
#include <memory>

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

