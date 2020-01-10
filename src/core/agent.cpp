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

#include <core/agent.h>
#include <core/worldBase.h>

Agent::Agent(size_t id, const AgentSettings& settings) :
    id_(id), settings_(settings), 
	position_(0, 0),
    velocity_(0, 0),
    next_velocity_(0, 0),
    goal_(0, 0),
	velocity_without_forces_(0,0),
	contact_forces_(0,0),
	viewing_direction_(0,0)
{
	// set the seed for random-number generation
	RNGengine_.seed((unsigned int)id);
}

void Agent::computeNeighbors(WorldBase* world)
{
	// get the query radius
	float range = getPolicy()->getInteractionRange();

	// perform the query and store the result
	neighbors_ = world->getNeighbours(position_, range, this);
}

NeighborList Agent::getNeighborSubsetInRange(float range) const
{
	NeighborList result; 
	
	// Add neighbors as long as they are close enough to the agent.
	// The "neighbors" list is sorted by distance, so filtering is easy.
	const float sqrRange = range * range;
	for (const auto& neighbor : neighbors_)
	{
		if ((neighbor.position - position_).sqrMagnitude() > sqrRange)
			break;
		result.push_back(neighbor);
	}
	return result;
}

void Agent::computeContactForces(WorldBase* world)
{
	contact_forces_ = getPolicy()->computeContactForces(this, world);
}

void Agent::updateVelocityAndPosition(float dt)
{
	// how should the agent change its velocity?
	const float relaxationTime = getPolicy()->getRelaxationTime();
	
	// a) instantly
	if (relaxationTime == 0)
	{
		velocity_without_forces_ = next_velocity_;
		velocity_ = next_velocity_;
	}

	// b) via forces and relaxation time
	else
	{
		const Vector2D& acceleration_velocityChange_withoutForces = (next_velocity_ - velocity_without_forces_) / relaxationTime;
		const Vector2D& acceleration_velocityChange = (next_velocity_ - velocity_) / relaxationTime;

		velocity_without_forces_ = velocity_without_forces_ + (acceleration_velocityChange_withoutForces * dt);
		velocity_ = velocity_ + (acceleration_velocityChange * dt);
	}

	// update the viewing direction, which ignores contact forces
	if (velocity_without_forces_.sqrMagnitude() > 0.01)
		viewing_direction_ = velocity_without_forces_.getnormalized();

	// apply forces
	const float mass = 80.0f; // TODO: parameter?
	const auto& acceleration_forces = contact_forces_ / mass;
	velocity_ = velocity_ + (acceleration_forces * dt);

	// update the position
	position_ = position_ + (velocity_ * dt);
}

void Agent::runPolicy(WorldBase* world)
{
	next_velocity_ = getPolicy()->getNewVelocity(this, world);
}

void Agent::setPosition(const Vector2D &position)
{
	position_ = position;
}

void Agent::setVelocity_ExternalApplication(const Vector2D &velocity, const Vector2D &viewingDirection)
{
	velocity_ = velocity;
	velocity_without_forces_ = velocity;
	viewing_direction_ = viewingDirection;
}

void Agent::setGoal(const Vector2D &goal)
{
    goal_ = goal;

	// look straight towards the goal
	if (goal_ != position_)
		viewing_direction_ = (goal_ - position_).getnormalized();
}

Policy* Agent::getPolicy() const
{
    return settings_.policy_;
}

Vector2D Agent::ComputePreferredVelocity() const
{
	const Vector2D toGoal(goal_ - position_);

	if (toGoal.sqrMagnitude() < getRadius() * getRadius())
		return Vector2D(0, 0);

	return toGoal.getnormalized() * getPreferredSpeed();
}

float Agent::computeRandomNumber(float min, float max)
{
	auto distribution = std::uniform_real_distribution<float>(min, max);
	return distribution(RNGengine_);
}