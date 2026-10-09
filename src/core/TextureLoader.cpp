#include "TextureLoader.h"
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "../../dependencies/stb/stb_image.h"

GLuint TextureLoader::LoadTexture(const char* imagePath, int& outWidth, int& outHeight) {
    int channels = 0;
    // Request 4 channels (Red, Green, Blue, Alpha)
    unsigned char* pixelData = stbi_load(imagePath, &outWidth, &outHeight, &channels, 4);
    if (!pixelData) {
        std::cerr << "Error: Unable to load asset at " << imagePath << std::endl;
        return 0;
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    // Apply linear interpolation for smooth scaling
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    // Upload raw bytes to the GPU VRAM
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, outWidth, outHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixelData);

    // Free the RAM buffer once sent to the graphics hardware
    stbi_image_free(pixelData);
    glBindTexture(GL_TEXTURE_2D, 0);

    return textureId;
}