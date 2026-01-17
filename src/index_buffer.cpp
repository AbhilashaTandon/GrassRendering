#include "index_buffer.h"
#include "opengl_error.h"
#include "gl_lib.h"

IndexBuffer::IndexBuffer(const unsigned int *data, unsigned int count)
{
    this->count = count;
    GLCheckError(glGenBuffers(1, &rendererID));
    GLCheckError(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, rendererID));
    GLCheckError(glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, GL_STATIC_DRAW));
}

IndexBuffer::~IndexBuffer()
{
    GLCheckError(glDeleteBuffers(1, &rendererID));
}

const void IndexBuffer::Bind()
{
    GLCheckError(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, rendererID));
}

const void IndexBuffer::Unbind()
{
    GLCheckError(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}