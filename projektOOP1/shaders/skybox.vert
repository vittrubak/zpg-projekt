#version 330 core

layout (location = 0) in vec3 vertexPosition;

out vec3 direction;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    direction = vertexPosition;
    mat4 viewWithoutTranslation = mat4(mat3(viewMatrix)); // vezme jen rotaci kamery, bez posunu, obloha je nekonečně daleko
    gl_Position = projectionMatrix * viewWithoutTranslation * vec4(vertexPosition, 1.0);
}
