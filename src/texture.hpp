#ifndef TEX_HPP
#define TEX_HPP

#include <string>

class Texture
{
private:
	unsigned int m_ID;
	std::string m_filePath;
	unsigned char* m_localBuffer;
	int m_width, m_height, m_BPP;

public:
	Texture(const std::string& path, const std::string& type);
	~Texture();

	void Bind(unsigned int slot = 0) const;
	void Unbind() const;

	// diffuse or specular
	std::string Type;
};

#endif // TEX_HPP