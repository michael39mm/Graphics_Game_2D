#version 430 core

out vec4 FragColor;

uniform vec4 u_Color;   // el alpha < 1 = shafaf (el buttons)

void main()
{
    FragColor = u_Color;
}
