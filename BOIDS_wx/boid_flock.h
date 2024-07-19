#ifndef BOID_FLOCK_H
#define BOID_FLOCK_H

#include <vector>
#include "boid_object.h"

class BoidFlock
{
public:
	BoidFlock();
	std::vector<BoidObject> flock;
	void init_flock(int width, int height);
	unsigned int population;

	/*!
	 * @brief 
	*/
	void draw(SpriteRenderer& renderer);
	/*!
	 * @brief 
	*/
	void update_pop(unsigned int newPop);

	/*!
	* @brief Calls the alignment operation on each boid in the flock against
	* other boids in the flock.
	*/
	void align_with_others();

	void move(float dt, int width, int height);

	/*!
	 * @brief 
	*/
	void separate_from_others();
	/*!
	 * @brief 
	*/
	void pull_to_others();
};

#endif