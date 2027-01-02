#ifndef VB_HPP
#define VB_HPP

class VertexBuffer
{
private:
	unsigned int m_ID = 0;

public:
	VertexBuffer(const void* data, unsigned int size);
	VertexBuffer() = default;

	~VertexBuffer();

	VertexBuffer(const VertexBuffer& other) = delete;
	VertexBuffer& operator=(const VertexBuffer& other) = delete;

	VertexBuffer(VertexBuffer&& other) noexcept;
	VertexBuffer& operator=(VertexBuffer&& other) noexcept;

	void bind() const;
	void unbind() const;
};

#endif // !VB_HPP
