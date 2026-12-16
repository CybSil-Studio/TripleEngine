#version 330 core

#pragma include "mesh_input.glsl"
#pragma include "frame.glsl"

out vec2 vUV;
out vec3 vNormal;
out vec3 vFragPos;

void main()
{
    vUV = aUV;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    vFragPos = vec3(uModel * vec4(aPosition, 1.0));

    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
}
