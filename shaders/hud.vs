#version 430 core
// El HUD (2D): el morab3 (0..1) w el u_Transform bey7arako w yekabaro (zay el 2D project)

layout (location = 0) in vec2 aPos;

uniform mat4 u_Transform;

void main()
{
    gl_Position = u_Transform * vec4(aPos, 0.0, 1.0);
}
