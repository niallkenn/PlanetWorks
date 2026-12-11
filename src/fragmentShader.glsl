#version 330 core

out vec4 FragColour;

in vec2 v_TexCoord;

uniform sampler2D u_Texture;

void main()
{
	vec4 texColour = texture(u_Texture, v_TexCoord);
	FragColour = texColour;
}