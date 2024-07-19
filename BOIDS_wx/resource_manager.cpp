#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif
#include "resource_manager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

std::map<std::string, Shader> ResourceManager::Shaders;
std::map<std::string, Texture2D> ResourceManager::Textures;

Texture2D ResourceManager::getTexture(std::string name)
{
    return Textures.at(name);
}

Shader ResourceManager::getShader(std::string name)
{
    return Shaders.at(name);
}

Texture2D ResourceManager::loadTexture(const char* file, bool alpha, std::string name)
{
    Textures[name] = loadTexture(file, alpha);
    return Textures[name];
}

Shader ResourceManager::loadShader(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile, std::string name)
{
    Shaders[name] = loadShader(vShaderFile, fShaderFile, gShaderFile);
    return Shaders[name];
}

void ResourceManager::clear()
{
    // delete al shaders
    for (auto mp : Shaders)
        glDeleteProgram(mp.second.ID);
    // delete all textures
    for (auto mp : Textures)
        glDeleteTextures(1, &mp.second.textureId);
}
// private implementation
Texture2D ResourceManager::loadTexture(const char* file, bool alpha)
{
    // create texture object
    Texture2D texture;
    if (alpha)
    {
        texture.internal_format = GL_RGBA;
        texture.image_format = GL_RGBA;
    }
    // load image
    int width, height, nrChannels;
    unsigned char* data = stbi_load(file, &width, &height, &nrChannels, 0);
    // now generate texture
    texture.generate(width, height, data);
    // and finally free image data
    stbi_image_free(data);
    return texture;
}
//private
Shader ResourceManager::loadShader(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile)
{
   // 1. retrieve the vertex/fragment source code from filePath
    std::string vertexCode;
    std::string fragmentCode;
    std::string geometryCode;
    try
    {
        // open files
        std::ifstream vertexShaderFile(vShaderFile);
        std::ifstream fragmentShaderFile(fShaderFile);
        std::stringstream vShaderStream, fShaderStream;
        // read file's buffer contents into streams
        vShaderStream << vertexShaderFile.rdbuf();
        fShaderStream << fragmentShaderFile.rdbuf();
        // close file handlers
        vertexShaderFile.close();
        fragmentShaderFile.close();
        // convert stream into string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
        // if geometry shader path is present, also load a geometry shader
        if (gShaderFile != nullptr)
        {
            std::ifstream geometryShaderFile(gShaderFile);
            std::stringstream gShaderStream;
            gShaderStream << geometryShaderFile.rdbuf();
            geometryShaderFile.close();
            geometryCode = gShaderStream.str();
        }
    }
    catch (std::exception e)
    {
        wxLogError("ERROR::SHADER: Failed to read shader files");
    }
    const char *vShaderCode = vertexCode.c_str();
    const char *fShaderCode = fragmentCode.c_str();
    const char *gShaderCode = geometryCode.c_str();
    // 2. now create shader object from source code
    Shader shader;
    shader.Compile(vShaderCode, fShaderCode, gShaderFile != nullptr ? gShaderCode : nullptr);
    return shader;
}
