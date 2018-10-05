/* Crowd Simulator Engine
** Copyright (C) 2019 - Inria Rennes - Rainbow - Julien Pettre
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
#include <CostFunctions/TtcaDca.h>
#include <iostream>
#include <fstream>

using namespace std;

int main( int argc, char * argv[] )
{
	CrowdSimulator crowdSimulator;	

	Agent * agent1 = new Agent();
	Agent * agent2 = new Agent();
	Policy * policy = new Policy();
    TtcaDcaAvoidance * avoidCostFunc = new TtcaDcaAvoidance();
    GoalReaching * goalReaching = new GoalReaching();

	Vector2D goalPos(0, 50);
	Vector2D goalPos2(-25, 25);
	policy->addCostFunction(avoidCostFunc, 1.0);
	policy->addCostFunction(goalReaching, 0.2);
	agent1->setPolicy(policy);
	agent1->setPosition(Vector2D(0, 0));
	agent1->setVelocity(Vector2D(0, 0));
	agent1->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent1->setGoal(goalPos);

	agent2->setPolicy(policy);
	agent2->setPosition(Vector2D(25, 25));
	agent2->setVelocity(Vector2D(0, 0));
	agent2->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent2->setGoal(goalPos2);
	
	crowdSimulator.addAgentToSimulation(agent1);
	crowdSimulator.addAgentToSimulation(agent2);
    crowdSimulator.setOutputDir("/home/fabien/git/CrowdVizu/build/TrajExample/TtcaDca/");
	float dt = 0.033;
	int iter = 0;
	int MAXITERATIONS = 10000;


    while ((agent1->getPosition() - goalPos).magnitude() > 5 && iter++ < MAXITERATIONS)
	{
		crowdSimulator.stepWorld(dt);
	}
}
