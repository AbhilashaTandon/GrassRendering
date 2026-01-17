#include "shader.h"
#include "vertex_buffer.h"
#include "index_buffer.h"
#include "opengl_error.h"
#include "blade.h"
#include "perspective.h"
#include "solid.h"
#include "random.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <iomanip>
#include <random>

#include <glm/gtc/type_ptr.hpp>
#include "main.h"

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main()
{
    initialize();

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

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);

    Shader grass_shader = Shader("../res/shaders/grass.vert", "../res/shaders/grass.frag");

    Shader dirt_shader = Shader("../res/shaders/dirt.vert", "../res/shaders/dirt.frag");

    std::vector<Shader> shaders = {grass_shader, dirt_shader};

    // GLCheckError(glPolygonMode(GL_FRONT_AND_BACK, GL_LINE));

    float last_frame = -0.03f;

    float moving_framerate_average = 0.f;

    float framerate_smoothing = .9f;

    float aspect_ratio = float(SCR_WIDTH) / float(SCR_HEIGHT);

    std::vector<Blade> grass;

    for (float i = -1.; i <= 1.; i += .2)
    {
        for (float j = -1.; j <= 1.; j += .2)
        {
            grass.push_back(Blade(glm::vec3(i + rand_shift(rng), 0., j + rand_shift(rng))));
        }
    }

    Solid ground = Solid(glm::vec3(0., 0., 0.));
    ground.MakeSurface(10, 10, 40., 40.);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        GLCheckError(glClearColor(0.6f, 0.808f, 0.922f, 1.0f));
        GLCheckError(glClear(GL_COLOR_BUFFER_BIT));

        // Clear the screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // TIME

        GLfloat time_val = (GLfloat)glfwGetTime();

        calculate_framerate(time_val, last_frame, moving_framerate_average, framerate_smoothing, window);

        grass_shader.setFloat("time", time_val);
        dirt_shader.setFloat("time", time_val);

        calculate_perspective(time_val, aspect_ratio, shaders);

        // put rendering commands here

        ground.render(dirt_shader, false);

        for (auto blade : grass)
        {
            blade.render(grass_shader);
        }

        // end of rendering
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void calculate_framerate(GLfloat time_val, float &last_frame, float &moving_framerate_average, float framerate_smoothing, GLFWwindow *window)
{
    // we use a moving average for the framerate

    float current_framerate = 1.f / (time_val - last_frame);
    moving_framerate_average = moving_framerate_average * framerate_smoothing + current_framerate * (1.f - framerate_smoothing);

    last_frame = time_val;

    std::stringstream framerate;
    framerate << std::fixed << std::setprecision(1) << moving_framerate_average << " FPS";

    glfwSetWindowTitle(window, framerate.str().c_str());
}

void calculate_perspective(GLfloat time_val, float aspect_ratio, std::vector<Shader> shaders)
{
    glm::vec3 cameraPos = glm::vec3(
        cos(time_val * .1) * cos(time_val) * 6.,
        glm::abs(sin(time_val * .1)) * 6. + .5,
        cos(time_val * .1) * sin(time_val) * 6.);

    glm::vec3 cameraTarget = glm::vec3(0.0f, 2.0f, 0.0f);

    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    float near_plane = 0.1f;
    float far_plane = 100.0f;

    struct coord_system coords = make_coord_system(near_plane, far_plane, cameraPos, cameraTarget, cameraUp, aspect_ratio);

    for (auto shader : shaders)
    {
        auto shader_id = shader.get_id();

        int model_mat_loc = glGetUniformLocation(shader_id, "model");
        int view_mat_loc = glGetUniformLocation(shader_id, "view");
        int proj_mat_loc = glGetUniformLocation(shader_id, "proj");

        glUniformMatrix4fv(model_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.model));
        glUniformMatrix4fv(view_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.view));
        glUniformMatrix4fv(proj_mat_loc, 1, GL_FALSE, glm::value_ptr(coords.proj));

        int camera_pos_vec_loc = glGetUniformLocation(shader_id, "camera_pos");
        glUniform3fv(camera_pos_vec_loc, 1, glm::value_ptr(cameraPos));
    }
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
