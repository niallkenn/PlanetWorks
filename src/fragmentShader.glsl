#version 330 core

out vec4 FragColour;

in vec2 v_TexCoord;
in vec3 colour;

uniform sampler2D u_Texture;
uniform bool hasTexture;

void main()
{
	vec4 texColour = texture(u_Texture, v_TexCoord);
	FragColour = vec4(colour, 1.0);

	if (hasTexture)
	{
		FragColour = texColour;
	}
}