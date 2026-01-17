#version 330 core
layout (location = 0) in vec4 aPos;
out vec4 pos;

uniform float time;
uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
uniform vec3 camera_pos;


void main()
{
    pos = proj * view * model * aPos;
    gl_Position = pos;
}