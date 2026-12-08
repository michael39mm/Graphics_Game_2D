#version 430 core
// El lamba el soghayara (zay lab 5): mafeesh lighting 3aleha

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
