#version 330 core

#define MAX_LIGHTS 8

struct Light
{
    int type; // 0 point, 1 directional, 2 spot
    vec3 position;
    vec3 direction;
    vec3 color;
    vec3 attenuation;
    float alpha;
    float beta;
};

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights = 0;
uniform int spotMode = 2; // 0 hard edge, 1 <alpha,1>, 2 <alpha,beta>

uniform vec3 cameraPosition = vec3(0.0);
uniform vec3 objectColor = vec3(1.0);
uniform float shininess = 16.0;
uniform float ambientStrength = 0.03;

out vec4 fragColor;

void main()
{
    vec3 normal = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 color = vertexColor * objectColor;

    vec3 result = ambientStrength * color;

    for (int index = 0; index < numberOfLights; index++)
    {
        vec3 lightVector;
        float att = 1.0;

        if (lights[index].type == 1) //smerovy
        {
            lightVector = normalize(-lights[index].direction);
        }
        else // bod, reflektor
        {
            lightVector = normalize(lights[index].position - worldPosition); //smer od bodu ke svetlu
            float d = length(lights[index].position - worldPosition); //vzdalenost od bodu ke svetlu
            vec3 k = lights[index].attenuation; // utlum
            att = clamp(1.0 / (k.x + k.y * d + k.z * d * d), 0.0, 1.0); //vypocet utlumu konst,lin,kva
        }

        if (lights[index].type == 2) //baterka
        {
            float dotLF = dot(normalize(lights[index].direction), -lightVector); // uhel smeru svetla a bodu
            float alpha = lights[index].alpha; //vnejsi kuzel
            float intens;
            if (spotMode == 0) //mody hran
                intens = dotLF > alpha ? 1.0 : 0.0; // pocitame s cos => cos1 = 0, cos0 = 180 
            else if (spotMode == 1)
                intens = (dotLF - alpha) / (1.0 - alpha);
            else
                intens = (dotLF - alpha) / (lights[index].beta - alpha);
            att *= clamp(intens, 0.0, 1.0);
        }

        float diff = max(dot(normal, lightVector), 0.0); //difusni, kolik světla dopada na povrch

        vec3 halfDir = normalize(lightVector + viewDir); // vector mezi kamerou a smeru svetla k bodu <-> (uhlopricka)
        float spec = pow(max(dot(normal, halfDir), 0.0), shininess); //tecka svetla
        if (dot(normal, lightVector) < 0.0) // kdyz je svetlo za nim tak neni tecka
            spec = 0.0;

        result += att * (diff * color + 0.3 * spec) * lights[index].color; // secteni svetel
    }

    fragColor = vec4(result, 1.0);
}
