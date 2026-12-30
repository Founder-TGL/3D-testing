#version 330 core

out vec4 FragColor;

in vec3 color;
in vec2 texCoord;
in vec3 normal;
in vec3 fragPos;
in vec4 fragPosLightSpace;
in mat3 TBN;


uniform sampler2D tex0;
uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform sampler2D shadowMap;
uniform vec3 viewPos;
uniform sampler2D normalMap;
uniform bool useNormalMap;

float ShadowCalculation(vec4 fragPosLightSpace);

void main()
{
    vec3 norm = normalize(normal);

    if (useNormalMap)
    {
        vec3 sampledNormal = texture(normalMap, texCoord * 10.0).rgb;

        sampledNormal = sampledNormal * 2.0 - 1.0;

        norm = normalize(TBN * sampledNormal);
    }
    
    vec3 lightDir = normalize(-lightDirection);

    // Ambient lighting
    float ambient = 0.15;

    // Diffuse lighting
    float diffuse = max(dot(norm, lightDir), 0.0);

    // Specular (Blinn-Phong)
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);

    float specularStrength = 5.0;
    float shininess = 8.0;

    float specular = 0.0;

    if (diffuse > 0.0)
    {
        specular = pow(
            max(dot(norm, halfwayDir), 0.0),
            shininess
        );
    }

    // Combine lighting
    float shadow = ShadowCalculation(fragPosLightSpace);

    vec3 lighting = (
        ambient +
        (1.0 - shadow) * (
            diffuse + specularStrength * specular
        )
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

    vec3 norm = normalize(normal);
    vec3 lightDir = normalize(-lightDirection);

    float bias = max(0.005 * (1.0 - dot(norm, lightDir)), 0.0005);

    float currentDepth = projCoords.z;

    float shadow = 0.0;

    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float closestDepth = texture(
                shadowMap,
                projCoords.xy + vec2(x, y) * texelSize
            ).r;

            shadow += currentDepth - bias > closestDepth ? 1.0 : 0.0;
        }
    }

    shadow /= 9.0;

    return shadow;
}