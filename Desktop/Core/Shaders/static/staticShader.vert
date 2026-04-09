#version 330 core
layout (location = 0) in vec3 aPos;

out vec4 aColor;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    aColor = vec4(0.5, 0.25, 0.55, 1.0);
}