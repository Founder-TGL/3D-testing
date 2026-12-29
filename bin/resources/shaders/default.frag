#version 330 core

out vec4 FragColor;

in vec3 color;
in vec2 texCoord;
in vec3 normal;
in vec3 fragPos;
in vec4 fragPosLightSpace;

uniform sampler2D tex0;
uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform sampler2D shadowMap;


float ShadowCalculation(vec4 fragPosLightSpace);

void main()
{
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize(-lightDirection);

    // Ambient lighting
    float ambient = 0.2;

    // Diffuse lighting
    float diffuse = max(dot(norm, lightDir), 0.0);

    // Combine lighting
    float shadow = ShadowCalculation(fragPosLightSpace);

    vec3 lighting = (
        ambient + (1.0 - shadow) * diffuse
    ) * lightColor;

    // Sample texture
    vec4 texColor = texture(tex0, texCoord);

    FragColor = vec4(texColor.rgb * lighting, texColor.a);


    
}

float ShadowCalculation(vec4 fragPosLightSpace)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    if (projCoords.z > 1.0 || projCoords.z < 0.0)
        return 0.0;

    if (projCoords.x < 0.0 || projCoords.x > 1.0 ||
        projCoords.y < 0.0 || projCoords.y > 1.0)
        return 0.0;

    float closestDepth = texture(shadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;

    vec3 norm = normalize(normal);
    vec3 lightDir = normalize(-lightDirection);

    float bias = max(0.005 * (1.0 - dot(norm, lightDir)), 0.0005);

    return currentDepth - bias > closestDepth ? 1.0 : 0.0;
}