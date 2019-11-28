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
#ifndef LIB_AGENTKDTREE_H
#define LIB_AGENTKDTREE_H

#include <vector>
#include "agent.h"
#include <nanoflann.hpp>

struct AgentPointCloud
{
	std::vector<std::pair<size_t, Vector2D>> agentPositions;

	AgentPointCloud(const std::vector<std::unique_ptr<Agent>>& agents)
	{
		agentPositions.resize(agents.size());
		for (size_t i = 0; i < agents.size(); ++i)
		{
			agentPositions[i] = std::pair<size_t, Vector2D>(agents[i]->getID(), agents[i]->getPosition());
		}
	}

	// Must return the number of data points
	inline size_t kdtree_get_point_count() const { return agentPositions.size(); }

	// Returns the dim'th component of the idx'th point in the class:
	// Since this is inlined and the "dim" argument is typically an immediate value, the
	//  "if/else's" are actually solved at compile time.
	inline double kdtree_get_pt(const size_t idx, const size_t dim) const
	{
		if (dim == 0) return agentPositions[idx].second.x();
		else return agentPositions[idx].second.y();
	}

	// Optional bounding-box computation: return false to default to a standard bbox computation loop.
	//   Return true if the BBOX was already computed by the class and returned in "bb" so it can be avoided to redo it again.
	//   Look at bb.size() to find out the expected dimensionality (e.g. 2 or 3 for point clouds)
	template <class BBOX>
	bool kdtree_get_bbox(BBOX& /* bb */) const { return false; }
};

typedef nanoflann::KDTreeSingleIndexAdaptor<
	nanoflann::L2_Simple_Adaptor<double, AgentPointCloud>,
	AgentPointCloud, 2> NanoflannKDTree;

class AgentKDTree
{
	AgentPointCloud pointCloud;
	NanoflannKDTree* kdTree;

public:
	AgentKDTree(const std::vector<std::unique_ptr<Agent>>& agents);
	~AgentKDTree();

	std::vector<size_t> FindAllAgentsInRange(const Vector2D& position, const float radius, const Agent* agentToIgnore) const;
	std::vector<size_t> FindKNearestAgents(const Vector2D& position, const size_t k, const Agent* agentToIgnore) const;
};

#endif //LIB_AGENTKDTREE_H