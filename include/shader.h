#pragma once
#include <string>

#include "gl_lib.h"

class Shader
{
public:
    Shader(const char *vert_path, const char *frag_path);
    inline unsigned int get_id() const { return programID; }
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setFloatMatrix4(const std::string &name, glm::f32 *value) const;
    // eventually add methods like those above for every data type
    void apply() const;

private:
    unsigned int programID;
};

void bind_shader(const char *file_path, unsigned int shader_id);

void shader_compilation_error(unsigned int shader_id);
