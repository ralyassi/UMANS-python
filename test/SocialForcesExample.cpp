/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
*/

#include <vector>
#include <iostream>
#include <core/crowdSimulator.h>
#include <core/agent.h>
#include <core/costFunction.h>
#include <core/world.h>
#include <tools/vector2D.h>
#include <CostFunctions/goalReaching.h>
#include <CostFunctions/socialforces.h>
#include <iostream>
#include <fstream>

using namespace std;

int main( int argc, char * argv[] )
{
	CrowdSimulator crowdSimulator;	

	Agent * agent1 = crowdSimulator.createAgent();
	Agent * agent2 = crowdSimulator.createAgent();
	std::shared_ptr<Policy> policy = make_shared<Policy>();
	std::shared_ptr<SocialForces> socialforces = make_shared<SocialForces>();

	Vector2D goalPos1(0, -10);
	policy->addCostFunction(socialforces, 0.6);
	agent1->setPolicy(policy);
	agent1->setPosition(Vector2D(0, 5));
	agent1->setVelocity(Vector2D(0, 0));
	agent1->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent1->setGoal(goalPos1);

	Vector2D goalPos2(0, 10);
	agent2->setPolicy(policy);
	agent2->setPosition(Vector2D(1, -5));
	agent2->setVelocity(Vector2D(0, 0));
	agent2->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent2->setGoal(goalPos2);
	
    crowdSimulator.setOutputDir("./output3/");
	float dt = 0.033;
	int iter = 0;
	int MAXITERATIONS = 10000;
    while ((agent1->getPosition() - goalPos1).magnitude() > 0.5 && iter++ < MAXITERATIONS)
	{
		crowdSimulator.stepWorld(dt);
	}
    system("pause");
}
