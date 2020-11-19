/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <core/agent.h>
#include <core/worldBase.h>
#include <3rd-party/ORCA/ORCASolver.h>

Agent::Agent(size_t id, const Agent::Settings& settings) :
	id_(id), settings_(settings),
	position_(0, 0),
	velocity_(0, 0),
	acceleration_(0, 0),
	contact_forces_(0, 0),
	preferred_velocity_(0, 0),
	goal_(0, 0),
	viewing_direction_(0, 0),
	next_acceleration_(0, 0),
	next_contact_forces_(0, 0)
{
	// set the seed for random-number generation
	RNGengine_.seed((unsigned int)id);
}

#pragma region [Simulation-loop methods]

void Agent::ComputeNeighbors(WorldBase* world)
{
	// get the query radius
	float range = getPolicy()->getInteractionRange();

	// perform the query and store the result
	neighbors_ = world->ComputeNeighbors(position_, range, this);
}

void Agent::ComputePreferredVelocity()
{
	if (hasReachedGoal())
		preferred_velocity_ = Vector2D(0, 0);

	else
		preferred_velocity_ = (goal_ - position_).getnormalized() * getPreferredSpeed();
}

void Agent::ComputeAcceleration(WorldBase* world)
{
	next_acceleration_ = getPolicy()->ComputeAcceleration(this, world);
}

void Agent::ComputeContactForces(WorldBase* world)
{
	next_contact_forces_ = getPolicy()->ComputeContactForces(this, world);
}

void Agent::updateViewingDirection()
{
	// update the viewing direction:
	// weighted average of the preferred and actual velocity
	const auto& vDiff = (2 * velocity_ + preferred_velocity_) / 3;
	if (vDiff.sqrMagnitude() > 0.01)
		viewing_direction_ = vDiff.getnormalized();
}

void Agent::UpdateVelocityAndPosition(WorldBase* world)
{
	const float dt = world->GetDeltaTime();

	// clamp the acceleration
	acceleration_ = clampVector(next_acceleration_, getMaximumAcceleration());

	// integrate the velocity; clamp to a maximum speed
	velocity_ = clampVector(velocity_ + (acceleration_*dt), getMaximumSpeed());

	// add contact forces
	contact_forces_ = next_contact_forces_;
	velocity_ += contact_forces_ / settings_.mass_ * dt;

	// update the position
	position_ += velocity_ * dt;

	updateViewingDirection();
}

#pragma endregion

#pragma region [Advanced getters]

bool Agent::hasReachedGoal() const
{
	return (goal_ - position_).sqrMagnitude() <= getRadius() * getRadius();
}

#pragma endregion

#pragma region [Basic setters]

void Agent::setPosition(const Vector2D &position)
{
	position_ = position;
}

void Agent::setVelocity_ExternalApplication(const Vector2D &velocity, const Vector2D &viewingDirection)
{
	velocity_ = velocity;
	viewing_direction_ = viewingDirection;
}

void Agent::setGoal(const Vector2D &goal)
{
	goal_ = goal;

	// look straight towards the goal
	if (goal_ != position_)
		viewing_direction_ = (goal_ - position_).getnormalized();
}

#pragma endregion

float Agent::ComputeRandomNumber(float min, float max)
{
	auto distribution = std::uniform_real_distribution<float>(min, max);
	return distribution(RNGengine_);
}