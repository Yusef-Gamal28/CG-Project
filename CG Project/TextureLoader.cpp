#include "TextureLoader.h"
#include "stb_image.h"
#include <iostream>
using namespace std;

unordered_map<string, unsigned int> TextureLoader::Textures;

void TextureLoader::Init()
{
    Textures["road"] = loadTexture("Assets/road.bmp");
    Textures["sky"] = loadTexture("Assets/sky.bmp");
    Textures["grass"] = loadTexture("Assets/grass.jpg");
}

GLuint TextureLoader::loadTexture(const char* filename)
{
    GLuint texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);

    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    }

    stbi_image_free(data);
    return texID;
}

GLuint TextureLoader::getTextureId(string textureName)
{
    if (Textures.find(textureName) == Textures.end())
        return -1;

    return Textures[textureName];
}