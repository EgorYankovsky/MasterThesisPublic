#version 330 core

out vec4 FragColor;
uniform float u_time;

void main()
{
    float red = max(sin(2.75 * u_time), max(cos(2.75 * u_time), 0.7154));

    vec3 color = vec3(0.);
    color = vec3(red,0.0,0.0);

    FragColor = vec4(color,1.0);
}