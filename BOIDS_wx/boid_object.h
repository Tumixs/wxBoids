#ifndef BOID_OBJECT_H
#define BOID__OBJECT_H

#include "simulation_object.h"
#include <vector>

class BoidObject : public SimulationObject
{
	float perception = 50.0f;
	float maxSpeed = 90.0f;
	float maxForce = 1.47f;
	float alignmentFactor = 1.3f;
	float cohesionFactor = 1.3f;
	float separationFactor = 1.45f;
public:

	bool isStuck = false;
	glm::vec2 acceleration = glm::vec2(0.0f, 0.0f);

	BoidObject();
	BoidObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite, glm::vec3 color = glm::vec3(1.0f),	glm::vec2 velocity = glm::vec2(0.0f, 0.0f));
	void move(float dt, int width, int height);

	/*!
	 * @brief Aligns the calling Boid to the flock
	 * @param flock 
	*/
	void align_with_others(std::vector<BoidObject>& flock);
	/*!
	 * @brief 
	*/
	void separate_from_others(std::vector<BoidObject>& flock);
	/*!
	 * @brief 
	*/
	void pull_to_others(std::vector<BoidObject>& flock);


	glm::vec2 setMag(glm::vec2 vct, float mag)
	{
		vct = glm::normalize(vct);
		vct *= mag;
		return vct;
	}


	glm::vec2 setLimit(glm::vec2 vct, float limit)
	{
		if (vct.length() > limit)
			vct = setMag(vct, limit);
		return vct;
	}
	
};

#endif
