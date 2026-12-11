#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTex;

out vec2 v_TexCoord;

uniform mat4 transform;

void main()
{
	gl_Position = transform * vec4(aPos, 0.0, 1.0);
	v_TexCoord = aTex;
}