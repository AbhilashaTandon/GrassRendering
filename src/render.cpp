#include "render.h"

unsigned int makeVBO(float vertices[], GLenum usage)
{
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(&vertices), vertices, usage);
    return VBO;
}
