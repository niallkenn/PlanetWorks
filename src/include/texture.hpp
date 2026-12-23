#ifndef TEX_HPP
#define TEX_HPP

#include <string>

class Texture
{
private:
	unsigned int m_ID = 0;
	std::string m_filePath;
	unsigned char* m_localBuffer;
	int m_width;
	int m_height;
	int m_BPP;

public:
	Texture(const std::string& path, const std::string& type);

	~Texture();

	Texture(const Texture& other) = delete;
	Texture& operator=(const Texture& other) = delete;

	Texture(Texture&& other) noexcept;
	Texture& operator=(Texture&& other) noexcept;

	void bind(unsigned int slot = 0) const;
	void unbind() const;

	// diffuse or specular
	std::string type;
};

#endif // TEX_HPP