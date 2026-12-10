#ifndef VB_HPP
#define VB_HPP

class VertexBuffer
{
private:
	unsigned int m_ID;

public:
	VertexBuffer(const void* data, unsigned int size);
	~VertexBuffer();

	void Bind();
	void Unbind();
};

#endif // !VB_HPP
