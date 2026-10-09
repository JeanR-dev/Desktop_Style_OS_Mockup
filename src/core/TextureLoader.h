#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <GLFW/glfw3.h>

class TextureLoader {
public:
    // Decodes an image file and allocates an OpenGL texture identifier
    static GLuint LoadTexture(const char* imagePath, int& outWidth, int& outHeight);
};

#endif