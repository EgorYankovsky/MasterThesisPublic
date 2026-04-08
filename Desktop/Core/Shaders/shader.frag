#version 330 core
out vec4 FragColor;

uniform vec4 quadColor;
in vec4 anomalyColor;

void main()
{
	FragColor = quadColor;
}