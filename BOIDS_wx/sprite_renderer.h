#ifndef SPRITE_RENDR
#define SPRITE_RENDR

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.h"
#include "texture.h"

class SpriteRenderer
{
public:
	SpriteRenderer(const Shader& shader);
	~SpriteRenderer();

	/*!
	 * @brief Renders a defined quad textured with  given sprite
	 * @param texture 
	 * @param position Model position (world space)
	 * @param size 
	 * @param rotate
	 * @param color 
	*/
	virtual void DrawSprite(const Texture2D& texture, glm::vec2 position, glm::vec2 size = glm::vec2(10.0f, 10.0f),
		float rotate = 0.0f, glm::vec3 color = glm::vec3(1.0f));
private:
	/*!
	 * @brief Shader used by the spriteRenderer
	*/
	Shader shader;
	unsigned int quadVAO;
	/*!
	 * @brief  Initializes and configures a default quad buffer (vertex attributes and texture coords)
	 * 
	*/
	void initRenderData();
};

#endif