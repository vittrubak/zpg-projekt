#version 330 core

in vec2 uv;

uniform sampler2D textureUnitID;
uniform sampler2D textureUnitID2;

out vec4 FragColor;

void main()
{
    vec4 color1 = texture(textureUnitID, uv);
    vec4 color2 = texture(textureUnitID2, uv);

    FragColor = mix(color1, color2, uv.x);
}
