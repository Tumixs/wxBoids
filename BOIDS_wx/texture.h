#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>

// Texture2D is able to store and configure a texture in OpenGL.
// It also hosts utility functions for easy management.
class Texture2D
{
public:
	unsigned int textureId{};
	/*!
	 * @brief Construct the `Texture2D` object with default wrapping and
	 * filtering modes, then glGenTextures() using textureId
	 * 
	 * @note default filtering mode = GL_LINEAR
	 * @note defualt wrap mode = GL_REPEAT
	*/
	Texture2D();
	unsigned int width;
	unsigned int height;
	unsigned int internal_format;
	unsigned int image_format;
	unsigned int wrap_s;
	unsigned int wrap_t;
	unsigned int filter_min;
	unsigned int filter_max;
	/*!
	 * @brief Binds the texture object with glBindTexture
	*/
	void bind() const;
	/*!
	 * @brief Binds the texture, loads the texture data and sets user filter
	 * and wrap modes
	 * @param width 
	 * @param height 
	 * @param data loaded from stbi
	*/
	void generate(unsigned int width, unsigned int height, unsigned char *data);
};
#endif
