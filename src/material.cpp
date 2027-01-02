#include "material.hpp"
#include <iostream>

Material::Material(std::vector<Texture> textures, float shininess, float emissionStrength)
	: flags(0), textures(std::move(textures)), shininess(shininess), emissionStrength(emissionStrength)
{
	for (unsigned int i = 0; i < this->textures.size(); i++)
	{
		std::string name = this->textures[i].type;

		if (name == "texture_diffuse")
			flags |= (uint8_t)(TexFlags::DIFFUSE);
		else if (name == "texture_specular")
			flags |= (uint8_t)(TexFlags::SPECULAR);
		else if (name == "texture_emission")
			flags |= (uint8_t)(TexFlags::EMISSION);
		else std::cerr << "ERROR::MATERIAL::CONSTRUCTOR::INVALID_TEXTURE_TYPE" << std::endl;
	}
}

void Material::bind(Shader& shader)
{
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		std::string name = textures[i].type;

		shader.setInt(("material." + name).c_str(), i);

		textures[i].bind(i);
	}
	
	shader.setInt("material.texture_flags", flags);
	shader.setFloat("material.emission_strength", emissionStrength);
	shader.setFloat("material.shininess", shininess);
}

void Material::updateTextures(std::vector<Texture> newTextures)
{
	textures = std::move(newTextures);

	flags = 0;

	for (const Texture& texture : textures)
	{
		if (texture.type == "texture_diffuse")
			flags |= (uint8_t)TexFlags::DIFFUSE;
		else if (texture.type == "texture_specular")
			flags |= (uint8_t)TexFlags::SPECULAR;
		else if (texture.type == "texture_emission")
			flags |= (uint8_t)TexFlags::EMISSION;
	}
}