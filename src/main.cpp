#include <vector>
#include <iostream>
#include <agent/agent.h>
#include <costFunction/costFunction.h>
#include <solver/solver.h>
#include <world/world.h>
#include <tools/vector2D.h>

#define MAX_AGENTS          100

int main( int argc, char * argv[] ){

    Agent *a = new Agent();
    a->printPosition();
    
    
    
    std::cout << "---------------" << std::endl;

    std::cout << world01.size->x << std::endl;

    std::cout << "---------------" << std::endl;


    std::vector<Agent*> agents;

    for(int i = 0; i < MAX_AGENTS; i++){ 
        agents.push_back(new Agent());
    }

    agents[20]->printPosition();

}
