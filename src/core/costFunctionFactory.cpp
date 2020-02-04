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
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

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
		std::cerr << "Error: cost function " << name << " does not exist. The following cost functions are known: ";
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