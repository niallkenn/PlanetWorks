#include <glad/glad.h>
#include "texture.hpp"
#include "stb_image.hpp"
#include <utility>
#include <iostream>

Texture::Texture(const std::string& path, const std::string& type)
	: m_ID(0), m_filePath(path), m_localBuffer(nullptr), m_width(0), m_height(0), m_BPP(0), type(type)
{
	// flip texture because opengl is weird, bottom left is 0, 0 not 0, height
	stbi_set_flip_vertically_on_load(true);
	m_localBuffer = stbi_load(path.c_str(), &m_width, &m_height, &m_BPP, 4);

	if (!m_localBuffer)
	{
		std::cerr << "ERROR::TEXTURE::FAILED_TO_LOAD::" << path << std::endl;
		std::cerr << stbi_failure_reason() << std::endl;
		return;
	}

	glGenTextures(1, &m_ID);
	glBindTexture(GL_TEXTURE_2D, m_ID);

	// texture settings
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	// give opengl the data
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_localBuffer);
	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(m_localBuffer);
	m_localBuffer = nullptr;
}

Texture::~Texture()
{
	if (m_ID != 0)
		glDeleteTextures(1, &m_ID);
}

Texture::Texture(Texture&& other) noexcept
	: m_ID(other.m_ID), m_filePath(std::move(other.m_filePath)), m_localBuffer(other.m_localBuffer),
		m_width(other.m_width), m_height(other.m_height), m_BPP(other.m_BPP), type(std::move(other.type))
{
	other.m_ID = 0;
	other.m_localBuffer = nullptr;
	other.m_width = 0;
	other.m_height = 0;
	other.m_BPP = 0;
}
Texture& Texture::operator=(Texture&& other) noexcept
{
	if (this != &other)
	{
		if (m_ID != 0)
			glDeleteTextures(1, &m_ID);

		m_ID = other.m_ID;
		m_filePath = std::move(other.m_filePath);
		m_localBuffer = other.m_localBuffer;
		m_width = other.m_width;
		m_height = other.m_height;
		m_BPP = other.m_BPP;
		type = std::move(other.type);
		
		other.m_ID = 0;
		other.m_localBuffer = nullptr;
		other.m_width = 0;
		other.m_height = 0;
		other.m_BPP = 0;
	}

	return *this;
}

void Texture::bind(unsigned int slot) const
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, m_ID);
}

void Texture::unbind() const
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

