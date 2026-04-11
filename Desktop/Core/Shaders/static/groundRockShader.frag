#version 330 core

uniform vec3 aCol;
out vec4 FragColor;

void main()
{
    FragColor = vec4(aCol, 1.0);
}