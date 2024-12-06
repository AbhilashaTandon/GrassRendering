#include "render.h"
#include "shader.h"
#include "vertex_buffer.h"
#include "index_buffer.h"
#include "error.h"

#include <iostream>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

void processInput(GLFWwindow *window);
void framebuffer_size_callback(GLFWwindow *window, int width, int height);

int main()
{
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

    float vertices[] = {
        0.5f, 0.5f, 0.0f,   // top right
        0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f, // bottom left
        -0.5f, 0.5f, 0.0f   // top left
    };
    unsigned int indices[] = {
        // note that we start from 0!
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };

    unsigned int vao;
    GLCheckError(glGenVertexArrays(1, &vao));
    GLCheckError(glBindVertexArray(vao));

    VertexBuffer vb(vertices, 12 * sizeof(vertices[0]));

    GLCheckError(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0));
    GLCheckError(glEnableVertexAttribArray(0));

    IndexBuffer ib = IndexBuffer(indices, 6);

    Shader vertex_shader = Shader("../res/shaders/shader.vert", GL_VERTEX_SHADER);
    Shader fragment_shader = Shader("../res/shaders/shader.frag", GL_FRAGMENT_SHADER);

    // dont use shader ids after this, we delete them in this method
    unsigned int shader_program = link_shaders(vertex_shader.get_id(), fragment_shader.get_id());

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        GLCheckError(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
        GLCheckError(glClear(GL_COLOR_BUFFER_BIT));

        // put rendering commands here

        GLCheckError(glUseProgram(shader_program));

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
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
