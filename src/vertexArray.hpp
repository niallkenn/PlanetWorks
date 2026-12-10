#ifndef VA_HPP
#define VA_HPP

#include "vertexBuffer.hpp"
#include "vertexBufferLayout.hpp"

class VertexArray
{
private:
	unsigned int m_ID;
public:
	VertexArray();
	~VertexArray();

	void AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout);

	void Bind() const;
	void Unbind() const;
};

#endif // VA_HPP
