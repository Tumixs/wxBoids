#ifndef RES_MNG
#define RES_MNG

#include <map>
#include <string>


#include <glad/glad.h>

#include "texture.h"
#include "shader.h"

// A static singleton ResourceManager class that hosts several
// functions to load Textures and Shaders. Each loaded texture
// and/or shader is also stored for future reference by string
// handles. All functions and resources are static and no 
// public constructor is defined.
class ResourceManager
{
public:
	/*!
	 * @brief A container (map) of Shader objects.
	*/
	static std::map<std::string, Shader> Shaders;
	/*!
	 * @brief A container (map) of 2D texture objects.
	*/
	static std::map<std::string, Texture2D> Textures;
	
	/*!
	 * @brief Retrieve a 2D Texture with its name
	 * @param name Key to retrieve texture from static map
	 * @return Returns a Texture2D object.
	*/
	static Texture2D getTexture(std::string name);
	/*!
	 * @brief Retrive a Shader program with its name.
	 * @param name Key to retrieve Shader fro static map.
	 * @return Returns a Shader.
	*/
	static Shader getShader(std::string name);

	/*!
	 * @brief 
	 * @param file 
	 * @param alpha 
	 * @param name 
	 * @return 
	*/
	static Texture2D loadTexture(const char *file, bool alpha, std::string name);
	static Shader loadShader(const char* vShaderFile, const char* fShaderFile,
		const char* gShaderFile, std::string name);
	// destructor
	static void clear();
private:
	// private constructor.
	// That is we do not want any actual resource manager objects. 
	// Its members and functions should be publicly available (static).
	ResourceManager() {}
	static Texture2D loadTexture(const char* file, bool alpha);
	static Shader loadShader(const char* vShaderFile, const char* fShaderFile,
		const char* gShaderFile);
};

#endif
