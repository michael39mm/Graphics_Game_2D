#version 430 core
// El fragment shader (zay lab 5 chapter 6): directional + 4 point + spot, kol wa7ed leh function w bengama3hom

out vec4 FragColor;

struct Material
{
    sampler2D diffuse;    // el sora (unit 0)
    sampler2D specular;   // el lam3a (unit 1)
    float shininess;
    bool hasDiffuse;      // law el mesh malhash sora nesta3mel el lon
    bool hasSpecular;
    vec3 color;
};

struct DirLight
{
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight
{
    vec3 position;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

#define NR_POINT_LIGHTS 4

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;
uniform DirLight dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform Material material;

uniform vec3 u_Tint;        // lon zyada (el interaction: masalan el telephone ye2a7mar)
uniform vec3 u_FogColor;    // el dalma el ba3eeda
uniform float u_FogStart;
uniform float u_FogEnd;

vec3 baseColor;
float specStrength;

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    vec3 ambient = light.ambient * baseColor;
    vec3 diffuse = light.diffuse * diff * baseColor;
    vec3 specular = light.specular * spec * specStrength;
    return ambient + diffuse + specular;
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

    vec3 ambient = light.ambient * baseColor;
    vec3 diffuse = light.diffuse * diff * baseColor;
    vec3 specular = light.specular * spec * specStrength;
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

    // Gowa el cone wala la2 (cos) + el 7erf el na3em
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    vec3 ambient = light.ambient * baseColor;
    vec3 diffuse = light.diffuse * diff * baseColor;
    vec3 specular = light.specular * spec * specStrength;
    return (ambient + diffuse * intensity + specular * intensity) * attenuation;
}

void main()
{
    // El lon el asly: el sora (law mawgooda) aw lon el material
    vec4 texel = vec4(material.color, 1.0);
    if (material.hasDiffuse)
        texel = texture(material.diffuse, TexCoords);
    if (texel.a < 0.1)
        discard;   // el 7etat el shafafa (zay wara2 el shagar)

    baseColor = texel.rgb * u_Tint;
    specStrength = material.hasSpecular ? texture(material.specular, TexCoords).r : 0.2;

    vec3 norm = normalize(Normal);
    if (!gl_FrontFacing)
        norm = -norm;   // law el wesh el tany bayen (models normals-ha ma2looba)
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = CalcDirLight(dirLight, norm, viewDir);
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir);

    // El dalma: kol ma teb3ed teb2a sawda
    float fog = clamp((length(viewPos - FragPos) - u_FogStart) / (u_FogEnd - u_FogStart), 0.0, 1.0);
    result = mix(result, u_FogColor, fog);

    FragColor = vec4(result, 1.0);
}
