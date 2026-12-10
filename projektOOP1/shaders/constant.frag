#version 330 core

uniform vec3 objectColor = vec3(1.0);

out vec4 fragColor;

void main()
{
    fragColor = vec4(objectColor, 1.0);
}
