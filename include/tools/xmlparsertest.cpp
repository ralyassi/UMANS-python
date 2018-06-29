//========================================================================
/*!
  @file		xmlparsertest.cpp
  @class	XMLParserTest
  @date    	29/6/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#include "xmlparsertest.h"
#include "math.h"

void XMLParserTest::test(const std::string &filename)
{
    XMLParser xml_parser_write;
    XMLParser xml_parser_read;
    float eps = 10E-8;

    size_t Nped = 1000;
    for(size_t i=0; i<Nped; i++)
    {
        XMLParser::AgentData agent1;
        agent1.id = i;
        agent1.radius = 0.25;
        agent1.pos.x = (rand()%100)/10.;
        agent1.pos.y = (rand()%100)/10.;
        agent1.goal.x = -(rand()%100)/10.;
        agent1.goal.y = -(rand()%100)/10.;
        agent1.goal_type = (rand()%2)? XMLParser::AgentData::eGoalLoc : XMLParser::AgentData::eGoalDir;
        xml_parser_write.agents.push_back(agent1);
    }

    size_t Nobs = 5;
    for(size_t i=0; i<Nobs; i++)
    {
        XMLParser::ObstacleData obs_i;
        XMLParser::Point2f p1(rand()%100,rand()%100);
        XMLParser::Point2f p2(rand()%100,rand()%100);
        obs_i.points.push_back(p1);
        obs_i.points.push_back(p2);
        xml_parser_write.obstacles.push_back(obs_i);
    }
    xml_parser_write.save(filename);


    xml_parser_read.load(filename);

    assert(xml_parser_read.agents.size() == Nped);
    assert(xml_parser_read.obstacles.size() == Nobs);

    for(size_t i=0; i<Nped; i++)
    {
        assert(fabs(xml_parser_read.agents[i].pos.x - xml_parser_write.agents[i].pos.x) < eps);
        assert(fabs(xml_parser_read.agents[i].pos.y - xml_parser_write.agents[i].pos.y) < eps);
        assert(fabs(xml_parser_read.agents[i].goal.x - xml_parser_write.agents[i].goal.x) < eps);
        assert(fabs(xml_parser_read.agents[i].goal.y - xml_parser_write.agents[i].goal.y) < eps);
        assert(xml_parser_read.agents[i].goal_type == xml_parser_write.agents[i].goal_type);
    }

    for(size_t i=0; i<Nobs; i++)
    {
        assert(fabs(xml_parser_read.obstacles[i].points[0].x - xml_parser_write.obstacles[i].points[0].x) < eps);
        assert(fabs(xml_parser_read.obstacles[i].points[0].y - xml_parser_write.obstacles[i].points[0].y) < eps);
        assert(fabs(xml_parser_read.obstacles[i].points[1].x - xml_parser_write.obstacles[i].points[1].x) < eps);
        assert(fabs(xml_parser_read.obstacles[i].points[1].y - xml_parser_write.obstacles[i].points[1].y) < eps);
    }

    std::cout << "Testing XML Parser finished successfully" << std::endl;
}
