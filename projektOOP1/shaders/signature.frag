#version 330 core

in vec3 vertexColor;

out vec4 fragColor;

void main()
{
    float shade = 0.35 + 0.65 * abs(normalize(vertexColor).z);
    fragColor = vec4(shade * vec3(0.15, 0.35, 1.0), 1.0);
}
