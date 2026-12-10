#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform int normalMode = 2; // 0 none, 1 model matrix, 2 normal matrix

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

void main()
{
    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz;

    if (normalMode == 0)
        worldNormal = normalize(normal);
    else if (normalMode == 1)
        worldNormal = normalize(mat3(modelMatrix) * normal);
    else
        worldNormal = normalize(transpose(inverse(mat3(modelMatrix))) * normal);

    vertexColor = color;

    gl_Position = projectionMatrix * viewMatrix * pos;
}
