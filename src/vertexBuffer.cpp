#include <glad/glad.h>
#include "vertexBuffer.hpp"
#include <iostream>

VertexBuffer::VertexBuffer(const void* data, unsigned int size)
	: m_ID(0)
{
	glGenBuffers(1, &m_ID);
	glBindBuffer(GL_ARRAY_BUFFER, m_ID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

	unbind();
}

VertexBuffer::~VertexBuffer()
{
	if (m_ID != 0)
		glDeleteBuffers(1, &m_ID);
}

VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
	: m_ID(other.m_ID)
{
	other.m_ID = 0;
}

VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
{
	if (this != &other)
	{
		if (m_ID != 0)
			glDeleteBuffers(1, &m_ID);

		m_ID = other.m_ID;
		other.m_ID = 0;
	}

	return *this;
}

void VertexBuffer::bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, m_ID);
}

void VertexBuffer::unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}