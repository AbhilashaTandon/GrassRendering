#pragma once

void calculate_perspective(GLfloat time_val, float aspect_ratio, Shader &shader_program);

void calculate_framerate(GLfloat time_val, float &last_frame, float &moving_framerate_average, float framerate_smoothing, GLFWwindow *window);

void processInput(GLFWwindow *window);

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
