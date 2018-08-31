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

int main( int argc, char * argv[] ){
	CrowdSimulator crowdSimulator;

	ofstream outfile1;
	outfile1.open("TestOut0.csv");
	ofstream outfile2;
	outfile2.open("TestOut1.csv");

	Agent * agent1 = new Agent();
	Agent * agent2 = new Agent();
	Policy * policy = new Policy();
	SocialForces * socialforces = new SocialForces();

	Vector2D goalPos(0, 10);
	policy->addCostFunction(socialforces, 0.6);
	agent1->setPolicy(policy);
	agent1->setPosition(Vector2D(0, 0));
	agent1->setVelocity(Vector2D(0, 0));
	agent1->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent1->setGoal(goalPos);

	agent2->setPolicy(policy);
	agent2->setPosition(Vector2D(-1, 0));
	agent2->setVelocity(Vector2D(0, 0));
	agent2->setPreferdSpeed(2);
	agent1->setRadius(1);
	agent2->setGoal(goalPos);
	
	crowdSimulator.addAgentToSimulation(agent1);
	crowdSimulator.addAgentToSimulation(agent2);
	float dt = 0.033;
	float time = 0;
	int iter = 0;
	int MAXITERATIONS = 10000;
	while ((agent1->getPosition() - goalPos).magnitude() > 5 && iter < MAXITERATIONS)
	{
		crowdSimulator.stepWorld(dt);
		time += dt;
		crowdSimulator.AppendPosInOutput(outfile1, time, agent1);
		crowdSimulator.AppendPosInOutput(outfile2, time, agent2);
		iter++;
	}
	outfile1.close();
	outfile2.close();
	system("pause");
}
