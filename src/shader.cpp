#include "error.h"
#include "shader.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

Shader::Shader(const std::string file_path, const GLenum shader_type)
{
    if (shader_type != GL_FRAGMENT_SHADER && shader_type != GL_VERTEX_SHADER)
    // eventually add support for other kinds of shaders
    {
        throw std::invalid_argument("shader type must be fragment or vertex, received: ");
        std::cerr << shader_type << '\n';
    }

    // create and set up shader in OpenGL
    this->m_RendererID = glCreateShader(shader_type);
    std::ifstream ifs(file_path);
    std::string code((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
    const char *code_c_str = code.c_str();
    GLCheckError(glShaderSource(this->m_RendererID, 1, &code_c_str, NULL));
    GLCheckError(glCompileShader(this->m_RendererID));

    // if shader compilation error
    int success;
    char infoLog[512];
    GLCheckError(glGetShaderiv(this->m_RendererID, GL_COMPILE_STATUS, &success));
    if (!success)
    {
        GLCheckError(glGetShaderInfoLog(this->m_RendererID, 512, NULL, infoLog));
        throw std::runtime_error("Error: Shader compilation failed\n");
        std::cerr << infoLog << std::endl;
    }
}

unsigned int link_shaders(unsigned int vertex_shader, unsigned int fragment_shader)
{
    unsigned int shader_program = glCreateProgram();

    GLCheckError(glAttachShader(shader_program, vertex_shader));
    GLCheckError(glAttachShader(shader_program, fragment_shader));
    GLCheckError(glLinkProgram(shader_program));

    int success;
    char infoLog[512];
    GLCheckError(glGetProgramiv(shader_program, GL_LINK_STATUS, &success));
    if (!success)
    {
        GLCheckError(glGetProgramInfoLog(shader_program, 512, NULL, infoLog));
        throw std::runtime_error("Error: shader linking failed\n");
        std::cerr << infoLog << std::endl;
    }

    GLCheckError(glUseProgram(shader_program));
    GLCheckError(glDeleteShader(vertex_shader));
    GLCheckError(glDeleteShader(fragment_shader));
    return shader_program;
}