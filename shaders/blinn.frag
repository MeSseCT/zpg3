#version 330 core

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct PointLight
{
    vec3 position;
    vec3 color;
    vec3 attenuation;
};

uniform Material material;
uniform PointLight light;
uniform vec3 cameraPosition;
uniform vec3 ambientColor;
uniform int useTexture;
uniform sampler2D textureUnitID;

in vec3 surfaceColor;
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;
out vec4 FragColor;

void main()
{
    vec3 objectColor = surfaceColor;
    if (useTexture == 1)
        objectColor *= texture(textureUnitID, uv).rgb;

    vec3 toLight = light.position - worldPosition;
    float distanceFromLight = length(toLight);
    vec3 L = normalize(toLight);
    vec3 N = normalize(worldNormal);
    vec3 V = normalize(cameraPosition - worldPosition);
    vec3 a = light.attenuation;
    float attenuation = 1.0 / (a.x + a.y * distanceFromLight + a.z * distanceFromLight * distanceFromLight);

    float lambert = max(dot(N, L), 0.0);
    float specularFactor = 0.0;
    vec3 halfDirection = L + V;
    if (lambert > 0.0 && dot(halfDirection, halfDirection) > 0.0)
    {
        vec3 H = normalize(halfDirection);
        specularFactor = pow(max(dot(N, H), 0.0), material.shininess);
    }

    vec3 ambient = ambientColor * material.ambient * objectColor;
    vec3 diffuse = material.diffuse * lambert * objectColor;
    vec3 specular = material.specular * specularFactor;
    FragColor = vec4(ambient + (diffuse + specular) * light.color * attenuation, 1.0);
}
