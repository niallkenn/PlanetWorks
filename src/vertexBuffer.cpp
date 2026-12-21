#include <glad/glad.h>
#include "vertexBuffer.hpp"
#include <iostream>

VertexBuffer::VertexBuffer(const void* data, unsigned int size)
	: m_ID(0)
{
	glGenBuffers(1, &m_ID);
	glBindBuffer(GL_ARRAY_BUFFER, m_ID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

	Unbind();
}

VertexBuffer::~VertexBuffer()
{
	std::cout << "Destroying VBO: " << m_ID << std::endl;
	glDeleteBuffers(1, &m_ID);
}

void VertexBuffer::Bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, m_ID);
}

void VertexBuffer::Unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}