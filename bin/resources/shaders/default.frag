#version 330 core

out vec4 FragColor;

in vec3 color;
in vec2 texCoord;
in vec3 normal;
in vec3 fragPos;

uniform sampler2D tex0;
uniform vec3 lightPos;
uniform vec3 lightColor;

void main()
{
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize(lightPos - fragPos);

    // Ambient lighting
    float ambient = 0.2;

    // Diffuse lighting
    float diffuse = max(dot(norm, lightDir), 0.0);

    // Combine lighting
    vec3 lighting = (ambient + diffuse) * lightColor;

    // Sample texture
    vec4 texColor = texture(tex0, texCoord);

    FragColor = vec4(texColor.rgb * lighting, texColor.a);
}