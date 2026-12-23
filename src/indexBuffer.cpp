#include <glad/glad.h>
#include "indexBuffer.hpp"

IndexBuffer::IndexBuffer(const unsigned int* data, unsigned int count)
	: m_ID(0), m_count(count)
{
	glGenBuffers(1, &m_ID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, GL_STATIC_DRAW);

	unbind();
}

IndexBuffer::~IndexBuffer()
{
	if (m_ID != 0)
		glDeleteBuffers(1, &m_ID);
}

IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
	: m_ID(other.m_ID), m_count(other.m_count)
{
	other.m_ID = 0;
	other.m_count = 0;
}

IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept
{
	if (this != &other)
	{
		if (m_ID != 0)
			glDeleteBuffers(1, &m_ID);

		m_ID = other.m_ID;
		m_count = other.m_count;

		other.m_ID = 0;
		other.m_count = 0;
	}

	return *this;
}
void IndexBuffer::bind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
}

void IndexBuffer::unbind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}