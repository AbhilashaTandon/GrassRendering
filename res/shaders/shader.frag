#version 330 core
in vec3 pos;
out vec4 FragColor;

void main()
{
    FragColor = vec4(pos.x * .8 + .5, pos.y * .8 + .5, 0.2f, 1.0f);
} 
