#ifndef IB_HPP
#define IB_HPP

class IndexBuffer
{
private:
	unsigned int m_ID = 0;
	unsigned int m_count = 0;

public:
	IndexBuffer(const unsigned int* data, unsigned int count);

	IndexBuffer() = default;

	~IndexBuffer();

	IndexBuffer(const IndexBuffer& other) = delete;
	IndexBuffer& operator=(const IndexBuffer& other) = delete;

	IndexBuffer(IndexBuffer&& other) noexcept;
	IndexBuffer& operator=(IndexBuffer&& other) noexcept;

	void bind() const;
	void unbind() const;
};

#endif // !IB_HPP
