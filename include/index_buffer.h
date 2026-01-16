#pragma once

class IndexBuffer
{

private:
    unsigned int rendererID; // internal id openGL uses to identify objects (shaders, vaos, buffers, etcs)
    unsigned int count;      // number of indices
public:
    IndexBuffer(const unsigned int *data, unsigned int count);
    ~IndexBuffer();

    const void Bind();
    const void Unbind();

    inline unsigned int GetCount() const { return count; }
};