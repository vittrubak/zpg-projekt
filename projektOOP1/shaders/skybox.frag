#version 330 core

in vec3 direction;

uniform samplerCube skyboxUnit; // krychlova textura

out vec4 FragColor;

void main()
{
    FragColor = texture(skyboxUnit, direction);
}
