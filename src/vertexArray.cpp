#include "vertexArray.hpp"

VertexArray::VertexArray()
	: m_ID(0)
{
	glGenVertexArrays(1, &m_ID);
}

VertexArray::~VertexArray()
{
	if (m_ID != 0)
		glDeleteVertexArrays(1, &m_ID);
}

VertexArray::VertexArray(VertexArray&& other) noexcept
	: m_ID(other.m_ID)
{
	other.m_ID = 0;
}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
{
	if (this != &other)
	{
		if (m_ID != 0)
			glDeleteVertexArrays(1, &m_ID);

		m_ID = other.m_ID;

		other.m_ID = 0;
	}

	return *this;
}

void VertexArray::addBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout)
{
	bind();
	vb.bind();
	const std::vector<VertexBufferElement>& elements = layout.GetElements();
	unsigned int offset = 0;
	
	for (unsigned int i = 0; i < elements.size(); i++)
	{
		const VertexBufferElement& element = elements[i];
		glVertexAttribPointer(i, element.count, element.type, element.normalised, layout.GetStride(), (const void*)(uintptr_t)offset);
		glEnableVertexAttribArray(i);

		offset += element.count * VertexBufferElement::GetSizeOfType(element.type);
	}
}

void VertexArray::bind() const
{
	glBindVertexArray(m_ID);
}

void VertexArray::unbind() const
{
	glBindVertexArray(0);
}