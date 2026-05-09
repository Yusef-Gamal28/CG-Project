#pragma once

#include <iostream>
#include "GL/glut.h"
#include <unordered_map>

using namespace std;

class TextureLoader
{
    static unordered_map<string, GLuint> Textures;
public:
   
    static void Init();
    static GLuint loadTexture(const char* filename);
    static GLuint getTextureId(string textureName);
};

