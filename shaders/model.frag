#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec4 inNormal;
layout(location = 2) in vec4 inColorMod;
layout(location = 3) in vec3 inPosition;
layout(location = 4) in mat4 inModelPos;

layout(location = 0) out vec4 outColor;


void main()
{
    //Hardcoding the light source
    vec3 lightPos = vec3( 0, 0, 20 );
    vec3 lightIntens = vec3( 1, 1, 1 );

    mat3 normalMatrix = transpose(inverse(mat3(inModelPos)));
    vec3 normal = normalize(normalMatrix * vec3(inNormal));

    vec3 fragPosition = vec3(inModelPos * vec4(inPosition, 1));
    vec3 directionToLight = lightPos - fragPosition;
    float brightness = dot(vec3(inNormal), directionToLight) / (length(directionToLight) * length(vec3(inNormal)));
    brightness = clamp(brightness, 0, 1);

    vec4 texColor = texture(texSampler, inUV);
    outColor = vec4(brightness * lightIntens * texColor.rgb, texColor.a);
    //outColor = texColor;// * inColorMod;
    
    //outColor = vec4(1,1,1,1);
    //gl_FragDepth = drawOrder;
}
