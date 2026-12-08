#version 430 core
// El vertex shader (zay lab 5): neb3at makan el fragment fel world w el normal w el texcoords

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec2 u_UVScale;   // el sora tetkarar kam marra (el ard w el 7itan)

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;   // el normal matrix (3ashan el scale)
    TexCoords = aTexCoords * u_UVScale;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
