#version 330 core

#define MAX_LIGHTS 16
const int DIRECTIONAL_LIGHT = 1;
const int SPOT_LIGHT = 2;

struct Light
{
    int type;
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    vec3 attenuation;
    float innerCutoff;
    float outerCutoff;
};

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

uniform Material material;
uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;
uniform vec3 cameraPosition;
uniform vec3 ambientColor;
uniform int useTexture;
uniform int isTree;
uniform sampler2D textureUnitID;

in vec3 surfaceColor;
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;
out vec4 FragColor;

float distanceAttenuation(vec3 coefficients, float distanceFromLight)
{
    return 1.0 / (coefficients.x + coefficients.y * distanceFromLight
                                + coefficients.z * distanceFromLight * distanceFromLight);
}

float spotIntensity(Light light, vec3 L)
{
    float angleCos = dot(light.direction, -L);
    return smoothstep(light.outerCutoff, light.innerCutoff, angleCos);
}

vec3 calculateLight(Light light, vec3 N, vec3 V, vec3 objectColor)
{
    vec3 L;
    float attenuation = 1.0;
    float spot = 1.0;

    if (light.type == DIRECTIONAL_LIGHT)
    {
        L = -light.direction;
    }
    else
    {
        vec3 toLight = light.position - worldPosition;
        float distanceFromLight = length(toLight);
        L = normalize(toLight);
        attenuation = distanceAttenuation(light.attenuation, distanceFromLight);

        if (light.type == SPOT_LIGHT)
            spot = spotIntensity(light, L);
    }

    float diffuse = max(dot(N, L), 0.0);
    float specular = 0.0;
    if (diffuse > 0.0)
    {
        vec3 R = reflect(-L, N);
        specular = pow(max(dot(R, V), 0.0), material.shininess);
    }

    return (material.diffuse * diffuse * objectColor + material.specular * specular)
         * light.color * light.intensity * attenuation * spot;
}

void main()
{
    vec3 objectColor = surfaceColor;
    if (useTexture == 1)
        objectColor *= texture(textureUnitID, uv).rgb;

    vec3 N = normalize(worldNormal);
    if (isTree == 1)
    {
        float shade = 0.3 + 0.7 * abs(N.y);
        objectColor *= shade;
    }
    vec3 V = normalize(cameraPosition - worldPosition);
    vec3 result = ambientColor * material.ambient * objectColor;
    for (int i = 0; i < numberOfLights; i++)
        result += calculateLight(lights[i], N, V, objectColor);

    FragColor = vec4(result, 1.0);
}
