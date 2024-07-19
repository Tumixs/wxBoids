#ifndef GAME_OBJ_H
#define GAME_OBJ_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "texture.h"
#include "sprite_renderer.h"

/// Container object for holding all state relevant for a single
/// simulation object entity. Each object in the game likely needs the
/// minimal of state as described within SimulationObject
class SimulationObject
{
public:
	/*!
	 * @brief default = (0.0f, 0.0f)
	*/
	glm::vec2 position;

	glm::vec2 size;
	glm::vec2 velocity;
	glm::vec3 color;
	float rotation;
	float isSolid;
	bool destroyed;
	Texture2D sprite;
	
	/*!
	 * @brief Default constructor
	 * Sets all members to default values.
	*/
	SimulationObject();

	/*!
	* @brief Constructor
	* @param pos Position of SimulationObject in world space
	* @param size Size of object
	* @param sprite 2D texture to be used to render object
	* @param color Object color
	* @param velocity Velocity of the object
	*/
	SimulationObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite, glm::vec3 color = glm::vec3(1.0f),
		glm::vec2 velocity = glm::vec2(0.0f, 0.0f));
	
	/*!
	 * @brief Draw the object to screen
	 * @param renderer Shader to use
	*/
	virtual void draw(SpriteRenderer& renderer);

};


#endif