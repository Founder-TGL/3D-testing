#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTex;
layout (location = 3) in vec3 aNormal;
layout (location = 4) in vec3 aTangent;

out vec3 color;
out vec2 texCoord;
out vec3 normal;
out vec3 fragPos;
out vec4 fragPosLightSpace;
out mat3 TBN;

uniform mat4 model;
uniform mat4 camMatrix;
uniform mat4 lightSpaceMatrix;



void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);

    fragPos = worldPos.xyz;

    normal = mat3(transpose(inverse(model))) * aNormal;

    color = aColor;
    texCoord = aTex;

    gl_Position = camMatrix * worldPos;

    fragPosLightSpace = lightSpaceMatrix * worldPos;

    vec3 N = normalize(mat3(transpose(inverse(model))) * aNormal);

    vec3 T = normalize(mat3(model) * aTangent);

    // Make tangent perpendicular to normal
    T = normalize(T - dot(T, N) * N);

    vec3 B = cross(N, T);

    TBN = mat3(T, B, N);
}