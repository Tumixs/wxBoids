#ifndef SIMULATION_H
#define SIMULATION_H
#include <glad/glad.h>
#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif
#include <vector>
#include <tuple>
#include "resource_manager.h"
#include "sprite_renderer.h"
//#include "boid_object.h"
#include "boid_flock.h"
#define DEBUG

//SimulationObject* boid;
BoidFlock Swarm;
float i = -0.3f;
float boidVelocity = 500.0f;
float boidradius = 15.0f;
glm::vec2 initialBoidVelocity = glm::vec2(100.0f, -350.0f);
SpriteRenderer* renderer;

enum class SimulationState
{
	SIMULATION_ACTIVE,
	SIMULATION_MENU,
	SIMULATION_PAUSE,
};

class Simulation
{
public:

	/*!
	 * @brief Default Ctor.
	*/
	Simulation();
	/*!
	 * @brief Ctor.
	 * @param width Width of simulation window
	 * @param height Height if simulation window
	*/
	Simulation(unsigned int width, unsigned int height);
	~Simulation();

	bool keys[1024];
	SimulationState state;
	unsigned int width, height;

	// initialize simulation state (load all shaders/textures/levels)
	void init();
	// simulation loops
	static void processInput(int keyCode);
	// i.e WXK_SPACE == 32, bool keys[32] = true

	void update(float dt);
	void render();

private:

};

Simulation::Simulation()
	:state(SimulationState::SIMULATION_ACTIVE), width(800), height(600)
{
}

inline Simulation::Simulation(unsigned int width, unsigned int height)
	: state(SimulationState::SIMULATION_ACTIVE), width(width), height(height)
{
}

Simulation::~Simulation()
{
}

inline void Simulation::init()
{
	// load shaders
	ResourceManager::loadShader("sprite.vert", "sprite.frag", nullptr, "sprite");
	// configure shaders
	glm::mat4 proj = glm::ortho(0.0f, static_cast<float>(width), static_cast<float>(height),
		0.0f, -1.0f, 1.0f);
	// Sprite Shader::setting texture sampler to texture unit
	ResourceManager::getShader("sprite").use().setInteger("image", 0);
	// Sprite Shader::setting projetion matrix
	ResourceManager::getShader("sprite").setMatrix4("projection", proj);
	// load texture
	ResourceManager::loadTexture("C:/Users/T-Enigma/source/repos/BOIDS/resources/textures/custom/blackbg.png", true, "blackbg");
	ResourceManager::loadTexture("../resources/textures/custom/boids1.png", true, "boids1");
	ResourceManager::loadTexture("../resources/textures/custom/boids2.png", true, "boids2");
	ResourceManager::loadTexture("../resources/textures/custom/rect.png", true, "boids3");
	ResourceManager::loadTexture("../resources/textures/custom/rect-boid.png", true, "boids4");
#ifdef LOG
	wxLogMessage("ResourcesManager::Loaded::Texture\n\t\t=>triangle1.png\n\t\t=>blackbg.png");
#endif // LOG

	// set render-specific controls
	renderer = new SpriteRenderer(ResourceManager::getShader("sprite"));
	Swarm.init_flock(width, height);

}

inline void Simulation::processInput(int KeyCode)
{

}

inline void Simulation::update(float dt)
{
	if (state == SimulationState::SIMULATION_ACTIVE)
	{
		Swarm.separate_from_others();
		Swarm.pull_to_others();
		Swarm.align_with_others();
		Swarm.move(dt, width, height);
		
	}

	
}

inline void Simulation::render()
{
	if (state == SimulationState::SIMULATION_ACTIVE || state == SimulationState::SIMULATION_PAUSE)
	{
		if (state == SimulationState::SIMULATION_PAUSE)
			return;
		// draw background
		renderer->DrawSprite(ResourceManager::getTexture("blackbg"),
			glm::vec2(0.0f, 0.0f), glm::vec2(width, height));
		// draw boid(s)
		Swarm.draw(*renderer);
	

	}
}

#endif // !SIMULATION_H
