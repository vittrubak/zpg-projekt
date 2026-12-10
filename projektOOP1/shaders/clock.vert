#version 330 core

layout (location = 0) in vec3 position;
layout (location = 2) in vec3 color;

out vec3 vertexColor;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform float secondAngle = 0.0;
uniform float minuteAngle = 0.0;
uniform float hourAngle = 0.0;

void main()
{
    float angle = 0.0;
    if (color == vec3(1.0, 0.0, 0.0)) angle = secondAngle; // red
    if (color == vec3(0.0, 1.0, 0.0)) angle = minuteAngle; // green
    if (color == vec3(0.0, 0.0, 1.0)) angle = hourAngle;   // blue

    mat2 rotation = mat2(cos(angle), sin(angle), -sin(angle), cos(angle));
    vec3 p = vec3(rotation * position.xy, position.z);

    vertexColor = color;
    if (color == vec3(1.0, 1.0, 0.0)) vertexColor = vec3(0.53f, 0.81f, 0.92f); // logo
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(p, 1.0);
}
