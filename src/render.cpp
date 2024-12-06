#include "error.h"
#include "render.h"

unsigned int makeVBO(float vertices[], GLenum usage)
{
    unsigned int VBO;
    GLCheckError(glGenBuffers(1, &VBO));
    GLCheckError(glBindBuffer(GL_ARRAY_BUFFER, VBO));
    GLCheckError(glBufferData(GL_ARRAY_BUFFER, sizeof(&vertices), vertices, usage));

    return VBO;
}
