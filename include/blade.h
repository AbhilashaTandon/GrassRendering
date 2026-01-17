#ifndef BLADE_H
#define BLADE_H

#include <gl_lib.h>
#include "opengl_error.h"
#include "vertex_buffer.h"
#include "index_buffer.h"
#include "shader.h"

// hyperparameters for grass blades
#define NUM_QUADS_PER_BLADE 4
#define BLADE_WIDTH .03f
#define GRAVITY_STRENGTH .01f

class Blade
{
    // class for a blade of grass
public:
    Blade(glm::vec3 origin);
    std::vector<float> get_vertices()
    {
        return this->vertices;
    }
    std::vector<unsigned int> get_indices()
    {
        return this->indices;
    }

    void render(const Shader s);

private:
    glm::vec3 particle_vel; // we generate blades of grass with a particle system, starting a particle at the ground and letting it move under the influence of gravity
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

#endif