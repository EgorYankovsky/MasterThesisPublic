#version 330 core
layout (location = 0) in vec3 aPosition;

out vec4 anomalyColor;

void main()
{
	gl_Position = vec4(aPosition, 1.0);
	anomalyColor = vec4(0.5, 0.25, 0.55, 1.0);
}
