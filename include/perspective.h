
#pragma once
// Include GLM core features
#include <glm/vec2.hpp>          // vec2
#include <glm/vec3.hpp>          // vec3
#include <glm/mat4x4.hpp>        // mat4
#include <glm/trigonometric.hpp> //radians

// Include GLM extension
#include <glm/ext/matrix_transform.hpp>  // translate, rotate
#include <glm/ext/matrix_clip_space.hpp> // perspective

#pragma once

#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtc/type_ptr.hpp>

struct coord_system
{
    glm::mat4 model;
    glm::mat4 view;
    glm::mat4 proj;
};

// i don't know why but it only works if the matrices are kept separate and multiplied in the vertex shader
struct coord_system make_coord_system(float near_plane, float far_plane, glm::vec3 cameraPos, glm::vec3 cameraTarget, glm::vec3 cameraUp, float aspect_ratio)
{

    glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 proj = glm::perspective(1.f, aspect_ratio, near_plane, far_plane);

    model = glm::rotate(model, glm::radians(0.f), cameraUp);

    view = glm::lookAt(cameraPos,
                       cameraTarget,
                       cameraUp);

    struct coord_system out;

    out.model = model;
    out.view = view;
    out.proj = proj;

    return out;
}