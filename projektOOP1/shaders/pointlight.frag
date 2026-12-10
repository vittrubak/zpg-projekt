#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform vec3 lightPosition = vec3(0.0);
uniform vec3 lightColor = vec3(1.0);
uniform vec3 attenuation = vec3(1.0, 0.35, 0.44); // constant, linear, quadratic
uniform vec3 cameraPosition = vec3(0.0);
uniform vec3 objectColor = vec3(1.0);
uniform float shininess = 16.0;
uniform float ambientStrength = 0.03;

out vec4 fragColor;

void main()
{
    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 color = vertexColor * objectColor;

    float d = length(lightPosition - worldPosition);
    float att = clamp(1.0 / (attenuation.x + attenuation.y * d + attenuation.z * d * d), 0.0, 1.0);

    float diff = max(dot(normal, lightDir), 0.0);

    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfDir), 0.0), shininess);
    if (dot(normal, lightDir) < 0.0)
        spec = 0.0;

    vec3 ambient = ambientStrength * color;
    vec3 diffuse = diff * color * lightColor;
    vec3 specular = 0.3 * spec * lightColor;

    fragColor = vec4(ambient + att * (diffuse + specular), 1.0);
}
