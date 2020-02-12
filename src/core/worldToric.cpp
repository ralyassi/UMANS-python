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

#include <core/worldToric.h>

using namespace nanoflann;
using namespace std;

WorldToric::WorldToric(float width, float height) 
	: WorldBase(TORIC), width_(width), height_(height)
{
}

void WorldToric::computeNeighbors_Displaced(const Vector2D& position, const Vector2D& displacement, float search_radius, const Agent* queryingAgent,
	NeighborList& result) const
{
	// agents
	const auto& agents = computeNeighboringAgents_Flat(position + displacement, search_radius, queryingAgent);
	for (const Agent* agent : agents)
		result.first.push_back(PhantomAgent(agent->getPosition() - displacement, agent->getVelocity(), agent));

	// obstacles
	const auto& obstacles = computeNeighboringObstacles_Flat(position + displacement, search_radius);
	for (const LineSegment2D& obs : obstacles)
		result.second.push_back(LineSegment2D(obs.first - displacement, obs.second - displacement));
}

NeighborList WorldToric::ComputeNeighbors(const Vector2D& position, float search_radius, const Agent* queryingAgent) const
{
	NeighborList result;
	computeNeighbors_Displaced(position, Vector2D(0, 0), search_radius, queryingAgent, result);

	if (position.x() - search_radius < -0.5*width_)
		computeNeighbors_Displaced(position, Vector2D(width_, 0), search_radius, queryingAgent, result);
	
	if (position.x() + search_radius > 0.5*width_)
		computeNeighbors_Displaced(position, Vector2D(-width_, 0), search_radius, queryingAgent, result);
	
	if (position.y() - search_radius < -0.5*height_)
		computeNeighbors_Displaced(position, Vector2D(0, height_), search_radius, queryingAgent, result);

	if (position.x() + search_radius > 0.5*height_)
		computeNeighbors_Displaced(position, Vector2D(0, -height_), search_radius, queryingAgent, result);

	return result;
}

void WorldToric::DoStep_MoveAllAgents()
{
	const float halfWidth = 0.5f * width_;
	const float halfHeight = 0.5f * height_;

#pragma omp parallel for
	for (int i = 0; i < (int)agents_.size(); i++)
	{
		Agent* agent = agents_[i];
		
		// update the agent's velocity and position as usual
		agent->UpdateVelocityAndPosition(delta_time_);
		
		// if the agent has crossed the bounding rectangle, warp it to the other side
		float x = agent->getPosition().x();
		float y = agent->getPosition().y();
		if (x > halfWidth)
			x -= width_;
		else if (x < -halfWidth)
			x += width_;
		if (y > halfWidth)
			y -= height_;
		else if (y < -halfWidth)
			y += height_;

		agent->setPosition(Vector2D(x,y));
	}
}
