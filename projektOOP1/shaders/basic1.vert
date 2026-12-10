#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;

out vec3 vertexColor;

uniform float angle = 0.0f;
uniform float size = 0.6f;
uniform vec3 translation = vec3(0.0f, 0.0f, 0.0f);
void main()
{
    float c = cos(radians(angle));
    float s = sin(radians(angle));
    
    vec3 p = vec3(position.x*c + position.z*s, position.y, -position.x*s + position.z*c);
    vertexColor = color;
    vec3 world = size*p + translation;

    // simple perspective, eye at z = 2
    float w = 1.0 - world.z / 2.0;
    // flip z: in clip space smaller z = closer
    gl_Position = vec4(world.x, world.y, -0.1 * world.z, w);
}
