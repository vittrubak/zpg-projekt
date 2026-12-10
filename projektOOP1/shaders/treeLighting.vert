#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

void main()
{
    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz;

    mat3 normalMatrix = mat3(transpose(inverse(modelMatrix)));
    worldNormal = normalize(normalMatrix * normal);

    if (gl_VertexID > 36443)
        vertexColor = vec3(0.2, 0.6, 0.15);  // leaves
    else
        vertexColor = vec3(0.45, 0.3, 0.15); // trunk

    gl_Position = projectionMatrix * viewMatrix * pos;
}