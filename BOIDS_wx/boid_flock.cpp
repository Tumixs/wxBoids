#include "boid_flock.h"
#include "resource_manager.h"
#include <random>

#define DEFAULT_POP 50

BoidFlock::BoidFlock()
{
}

void BoidFlock::init_flock(int width, int height)
{
	population = DEFAULT_POP;
	std::uniform_int_distribution<int> dir(0, 360);
	std::uniform_int_distribution<int> w(0, 1300);
	std::uniform_int_distribution<int> h(0, 600);
	std::default_random_engine e;
	for (unsigned int i = 0; i < population; i++)
	{
		BoidObject temp(glm::vec2(w(e), h(e)), glm::vec2(25.0f, 15.0f), ResourceManager::getTexture("boids3"), glm::vec3(0.6f, 0.9f, 0.5f));
		// assign random headings
		auto rot = dir(e);
		// magic vel of (40,30)
		auto vel = glm::vec2(150.0f * cos(rot), 110.0f * sin(rot)); //15pxsec
		temp.velocity = vel;
		temp.rotation = atan2(temp.velocity.y, temp.velocity.x);	 // rotate object to face heading
		flock.push_back(temp);
	}
}

void BoidFlock::update_pop(unsigned int newPop)
{
}


void BoidFlock::align_with_others()
{
	for (auto& p : flock)
		p.align_with_others(flock);
}

void BoidFlock::separate_from_others()
{
	for (auto& p : flock)
		p.separate_from_others(flock);
}

void BoidFlock::pull_to_others()
{
	for (auto& p : flock)
		p.pull_to_others(flock);
}

void BoidFlock::move(float dt, int width, int height)
{
	for (auto& p : flock)
	{
		p.move(dt, width, height);
	}
}


void BoidFlock::draw(SpriteRenderer& renderer)
{
	for (auto& boid : this->flock)
	{

		boid.position = glm::vec2(boid.position.x, boid.position.y);
	
		boid.draw(renderer);
	}
}
