#version 330 core

#pragma include "screen_input.glsl"

out vec2 vUV;

void main()
{
    vUV = aUV;
    gl_Position = vec4(aPosition, 0.0, 1.0);
}
