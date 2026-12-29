#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTex;
layout (location = 3) in vec3 aNormal;

out vec3 color;
out vec2 texCoord;
out vec3 normal;
out vec3 fragPos;
out vec4 fragPosLightSpace;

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
}