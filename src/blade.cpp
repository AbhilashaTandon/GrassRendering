#include "blade.h"
#include <glm/gtc/random.hpp>

Blade::Blade(glm::vec3 origin)
{
    // we generate blades through a particle system where we simulate a particle falling under the influence of gravity after being fired at an arbitrary velocity from the ground

    float x_vel = glm::gaussRand(0.f, .25f);
    float z_vel = glm::gaussRand(0.f, .25f);
    float y_vel = glm::gaussRand(.1f, .1f);
    this->particle_vel = glm::vec3(x_vel, y_vel, z_vel);
    glm::vec3 blade_dir = glm::normalize(glm::vec3(-z_vel, 0.f, x_vel)); // vector perpendicular to particle_vel and on ground plane. the blade width extends in this direction

    for (float i = 0.f; i <= NUM_QUADS_PER_BLADE; i += 1.f)
    {
        glm::vec3 blade_center(origin.x + x_vel * i, origin.y + y_vel * i - GRAVITY_STRENGTH * i * i * .5, origin.z + z_vel * i);

        glm::vec3 left_side = blade_center - blade_dir * BLADE_WIDTH;
        glm::vec3 right_side = blade_center + blade_dir * BLADE_WIDTH;

        this->vertices.push_back(left_side.x);
        this->vertices.push_back(left_side.y);
        this->vertices.push_back(left_side.z);
        this->vertices.push_back(right_side.x);
        this->vertices.push_back(right_side.y);
        this->vertices.push_back(left_side.z);
    }

    for (unsigned int i = 0; i < NUM_QUADS_PER_BLADE; i++)
    {
        // first triangle
        this->indices.push_back(i * 2);
        this->indices.push_back(i * 2 + 1);
        this->indices.push_back(i * 2 + 3);

        // second triangle
        this->indices.push_back(i * 2);
        this->indices.push_back(i * 2 + 2);
        this->indices.push_back(i * 2 + 3);
    }
}

void Blade::render()
{
    // TODO: add a method like this for the solid class
    unsigned int vao;
    GLCheckError(glGenVertexArrays(1, &vao));
    GLCheckError(glBindVertexArray(vao));

    VertexBuffer vb(vertices.data(), vertices.size() * sizeof(vertices[0]));

    GLCheckError(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0));
    GLCheckError(glEnableVertexAttribArray(0));

    IndexBuffer ib = IndexBuffer(indices.data(), indices.size());

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}
