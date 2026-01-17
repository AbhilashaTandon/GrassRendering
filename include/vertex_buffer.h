#pragma once

class VertexBuffer
{
private:
    unsigned int rendererID; // internal id openGL uses to identify objects (shaders, vaos, buffers, etcs)

public:
    VertexBuffer(const float *data, unsigned int size);
    ~VertexBuffer();

    const void Bind();
    const void Unbind();
};