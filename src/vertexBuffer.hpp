#ifndef VB_HPP
#define VB_HPP

class VertexBuffer
{
private:
	unsigned int m_ID;

public:
	VertexBuffer(const void* data, unsigned int size);
	~VertexBuffer();

	void Bind() const;
	void Unbind() const;
};

#endif // !VB_HPP
