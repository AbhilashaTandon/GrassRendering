#include "opengl_error.h"
#include "vertex_buffer.h"
#include "gl_lib.h"

VertexBuffer::VertexBuffer(const float *data, unsigned int size)
{
    GLCheckError(glGenBuffers(1, &rendererID));
    GLCheckError(glBindBuffer(GL_ARRAY_BUFFER, rendererID));
    GLCheckError(glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW));
}

VertexBuffer::~VertexBuffer()
{
    GLCheckError(glDeleteBuffers(1, &rendererID));
}

const void VertexBuffer::Bind()
{
    GLCheckError(glBindBuffer(GL_ARRAY_BUFFER, rendererID));
}

const void VertexBuffer::Unbind()
{
    GLCheckError(glBindBuffer(GL_ARRAY_BUFFER, 0));
}
