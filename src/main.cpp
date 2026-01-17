#include "shader.h"
#include "vertex_buffer.h"
#include "index_buffer.h"
#include "error.h"
#include "blade.h"
#include "perspective.h"
#include "solid.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <iomanip>

#include <glm/gtc/type_ptr.hpp>

#include <random>

typedef std::mt19937 MyRNG; // the Mersenne Twister with a popular choice of parameters
uint32_t seed_val;          // populate somehow

MyRNG rng; // e.g. keep one global instance (per thread)

void initialize()
{
    rng.seed(seed_val);
}

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

void processInput(GLFWwindow *window);
void framebuffer_size_callback(GLFWwindow *window, int width, int height);

int main()
{
    initialize();

    std::normal_distribution<double> rand_shift(0., .05);

    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // glfw window creation
    // --------------------
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Blade b = Blade(glm::vec3(0., 0., 0.));

    // std::vector<float>
    //     vertices = b.get_vertices();
    // std::vector<unsigned int> indices = b.get_indices();

    // unsigned int vao;
    // GLCheckError(glGenVertexArrays(1, &vao));
    // GLCheckError(glBindVertexArray(vao));

    // VertexBuffer vb(vertices.data(), vertices.size() * sizeof(vertices[0]));

    // GLCheckError(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0));
    // GLCheckError(glEnableVertexAttribArray(0));

    // IndexBuffer ib = IndexBuffer(indices.data(), indices.size());

    Shader shader_program = Shader("../res/shaders/shader.vert", "../res/shaders/shader.frag");

    // GLCheckError(glPolygonMode(GL_FRONT_AND_BACK, GL_LINE));

    float last_frame = -0.03f;

    float moving_framerate_average = 0.f;

    float framerate_smoothing = .9f;

    // PERSPECTIVE

    float aspect_ratio = float(SCR_WIDTH) / float(SCR_HEIGHT);

    // glm::vec3 cameraTarget = glm::vec3(0.0f, 2.0f, 0.0f);
    // glm::vec3 cameraPos = glm::vec3(0., 1., 12.);

    // glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    // float near_plane = 0.1f;
    // float far_plane = 100.0f;

    std::vector<Blade> grass;

    for (float i = -1.; i <= 1.; i += .2)
    {
        for (float j = -1.; j <= 1.; j += .2)
        {
            grass.push_back(Blade(glm::vec3(i + rand_shift(rng), 0., j + rand_shift(rng))));
        }
    }

    glm::vec3 cameraTarget = glm::vec3(0.0f, 2.0f, 0.0f);

    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    float near_plane = 0.1f;
    float far_plane = 100.0f;

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        GLCheckError(glClearColor(0.6f, 0.808f, 0.922f, 1.0f));
        GLCheckError(glClear(GL_COLOR_BUFFER_BIT));

        // put rendering commands here

        // Clear the screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // TIME

        GLfloat time_val = (GLfloat)glfwGetTime();

        float current_framerate = 1.f / (time_val - last_frame);
        moving_framerate_average = moving_framerate_average * framerate_smoothing + current_framerate * (1.f - framerate_smoothing);

        last_frame = time_val;

        std::stringstream framerate;
        framerate << std::fixed << std::setprecision(1) << moving_framerate_average << " FPS";

        glfwSetWindowTitle(window, framerate.str().c_str());

        shader_program.setFloat("time", time_val);

        // PERSPECTIVE

        glm::vec3 cameraPos = glm::vec3(cos(time_val) * 6., 1., sin(time_val) * 6.);

        struct coord_system coords = make_coord_system(near_plane, far_plane, cameraPos, cameraTarget, cameraUp, aspect_ratio);

        int model_mat_loc = glGetUniformLocation(shader_program.get_id(), "model");
        int view_mat_loc = glGetUniformLocation(shader_program.get_id(), "view");
        int proj_mat_loc = glGetUniformLocation(shader_program.get_id(), "proj");

        glUniformMatrix4fv(model_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.model));
        glUniformMatrix4fv(view_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.view));
        glUniformMatrix4fv(proj_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.proj));

        int camera_pos_vec_loc = glGetUniformLocation(shader_program.get_id(), "camera_pos");

        glUniform3fv(camera_pos_vec_loc, 1, glm::value_ptr(cameraPos));

        shader_program.apply();

        for (auto blade : grass)
        {
            blade.render();
        }

        // end of rendering
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    GLCheckError(glViewport(0, 0, width, height));
}
