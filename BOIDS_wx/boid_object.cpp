#include <wx/log.h>
#include "boid_object.h"
constexpr auto PI = 3.1415926535897932384626433832795;

BoidObject::BoidObject()
	:SimulationObject()
{
}

BoidObject::BoidObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite, glm::vec3 color, glm::vec2 velocity)
	:SimulationObject(pos, size, sprite, color, velocity)
{
}

/*!
 * @brief milisec factor
*/
float milifactor = 0.001f;
/*!
 * @brief Moves the object through space
 * @param dt compensate for CPU lag
 * @param width screen width
 * @param height 
*/
void BoidObject::move(float dt, int width, int height)
{
	float magnitude = 18.0f;
	float fwidth = static_cast<float>(width);
	float fheight = static_cast<float>(height);
	if (position.y <= 1.0f)
		position.y = fheight - 1.0f;
	else if (position.y >= fheight - 0.1f)
		position.y = 1.0f;
	if (position.x >= fwidth - 0.1f)
		position.x = 1.0f;
	else if (position.x <= 1.0f)
		position.x = fwidth - 0.1f;

	position += velocity * dt * milifactor;
	velocity += acceleration;
	velocity = setLimit(velocity, maxSpeed);

	
	auto rot = atan2(velocity.y, velocity.x);
	//if (rot >= PI / 36)	// limit rotation
	rotation = rot;

	acceleration = glm::vec2(0.0f, 0.0f);

}

void BoidObject::align_with_others(std::vector<BoidObject>& flock)
{
	//BoidObject::perception = 60.0f;
	glm::vec2 Vavg{0.0f};
	int count{};

	for (auto &other : flock)
	{
		if (glm::distance(this->position, other.position) < BoidObject::perception && &other != this)
		{
			Vavg += other.velocity;
			count++;
		}
	}
	if (count)
	{
		Vavg /= count;
		Vavg = setMag(Vavg, maxSpeed); // Get avg direction but not mag
		Vavg -= this->velocity;
		//wxLogMessage("Vavg Mag: (%f, %f); length: %f", Vavg.x, Vavg.y, glm::length(Vavg));
		Vavg = setLimit(Vavg, maxForce);	// limit steer force (per time)
		//wxLogMessage("Vavg new Mag after limit: (%f, %f); new length: %f", Vavg.x, Vavg.y, glm::length(Vavg));
		this->acceleration += Vavg * alignmentFactor; // force superposition/accumulation
	}
}

void BoidObject::separate_from_others(std::vector<BoidObject>& flock)
{
	//BoidObject::perception = 50.0f;
	glm::vec2 Vaway{};
	int count{};

	for (auto& other : flock)
	{
		float dist = glm::distance(this->position, other.position);
		if ( dist < BoidObject::perception && &other != this)
		{
			glm::vec2 diff = glm::vec2(this->position - other.position);
			diff /= dist; // the closer the stronger
			Vaway += diff;
			count++;
		}
	}
	if (count)
	{
		Vaway /= count;
		Vaway = setMag(Vaway, maxSpeed);
		Vaway -= this->velocity;
		Vaway = setLimit(Vaway, maxForce);
		this->acceleration += Vaway * separationFactor;
	}
}

void BoidObject::pull_to_others(std::vector<BoidObject>& flock)
{
	//BoidObject::perception = 40.0f;
	glm::vec2 Pavg{ 0.0f };
	int count{};

	for (auto& other : flock)
	{
		if (glm::distance(this->position, other.position) < BoidObject::perception && &other != this)
		{
			Pavg += other.position;
			count++;
		}
	}
	if (count)
	{
		Pavg /= count;
		Pavg -= this->position;
		Pavg = setMag(Pavg, maxSpeed);
		Pavg -= this->velocity;
		Pavg = setLimit(Pavg, maxForce);
		this->acceleration += Pavg * cohesionFactor;

	}
}
