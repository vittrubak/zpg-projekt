#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in mat4 instanceMatrix;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

void main()
{
    mat4 m = modelMatrix * instanceMatrix;
    vec4 pos = m * vec4(position, 1.0);
    worldPosition = pos.xyz;
    worldNormal = normalize(mat3(m) * normal); // uniform scale
    if (gl_VertexID > 36443)
        vertexColor = vec3(0.2, 0.6, 0.15);  // listy
    else
        vertexColor = vec3(0.45, 0.3, 0.15); // kmen
    gl_Position = projectionMatrix * viewMatrix * pos;
}
