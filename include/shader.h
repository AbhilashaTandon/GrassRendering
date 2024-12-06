#pragma once
#include <string>

#include "gl_lib.h"

class Shader
{
public:
    Shader(const char *vert_path, const char *frag_path);
    inline unsigned int get_id() { return programID; }

private:
    unsigned int programID;
};

void bind_shader(const char *file_path, unsigned int shader_id);

void shader_compilation_error(unsigned int shader_id);
