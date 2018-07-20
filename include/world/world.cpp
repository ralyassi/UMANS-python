#include <world/world.h>

World::World()//:
    //agents_(),obstacles_()
{
    //! @warning the parameters used for initializing lqDB are not optimized, it should be determined, yet should work well
    lqDB = lqCreateDatabase2D(0, 0, 10000, 10000, 10, 10);
    lqProxies.reserve(agents_.size());
    for (size_t i=0; i<agents_.size(); i++)
    {
        lqClientProxy2D *proxy = new lqClientProxy2D;
        lqInitClientProxy2D(proxy, agents_[i]);
        lqProxies.push_back(proxy);
        lqUpdateForNewLocation(lqDB, proxy, agents_[i]->getPosition().x(), agents_[i]->getPosition().y());
    }
}

std::vector<Agent *> World::getNeighboursOfAgent(int agent_id, float search_radius)
{
    std::vector<Agent*> neighbors;
    lqMapOverAllObjectsInLocality (lqDB,
                                   agents_[agent_id]->getPosition().x(), agents_[agent_id]->getPosition().y(),
                                   agents_[agent_id]->getVelocity().x(), agents_[agent_id]->getVelocity().y(),
                                   search_radius,
                                   false,
                                   perNeighborCallBackFunction,
                                   (void*)&neighbors);
    return neighbors;
}

void World::setAgents(const std::vector<Agent *> &agents)
{
    agents_ = agents;
}

void World::setObstacles(const std::vector<Obstacle *> &obstacles)
{
    obstacles_ = obstacles;
}

void World::perNeighborCallBackFunction(void *clientObject, float, void *clientQueryState)
{
    std::vector<Agent*> & results = *((std::vector<Agent*>*) clientQueryState);
    results.push_back ((Agent*)clientObject);
}

void World::doStep()
{
    for(size_t i=0; i<agents_.size(); i++)
    {
        lqUpdateForNewLocation(lqDB, lqProxies[i], agents_[i]->getPosition().x(), agents_[i]->getPosition().y());
    }
}
