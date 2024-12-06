#pragma once
#include <string>

#include "gl_lib.h"

class Shader
{
public:
    Shader(std::string file_path, GLenum shaderType);
    inline unsigned int get_id() { return m_RendererID; }

private:
    unsigned int m_RendererID;
};

unsigned int link_shaders(unsigned int vertex_shader, unsigned int fragment_shader);