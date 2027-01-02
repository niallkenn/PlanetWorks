#ifndef SHADER_HPP
#define SHADER_HPP

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader
{
private:
	unsigned int m_ID = 0;
	const char* m_vertexPath;
	const char* m_fragmentPath;

	std::string readShaderCode(const char* path) const;
	unsigned int compileShader(GLenum type, const char* shaderCode) const;
	int getUniformLocation(const std::string& name) const;
public:
	Shader(const char* vertexPath, const char* fragmentPath);

	~Shader();

	Shader(const Shader& other) = delete;
	Shader& operator=(const Shader& other) = delete;

	Shader(Shader&& other) noexcept;
	Shader& operator=(Shader&& other) noexcept;

	void use();
	bool build();

	// set uniform functions
	void setBool(const std::string& name, bool value) const;
	void setInt(const std::string& name, int value) const;
	void setFloat(const std::string& name, float value) const;
	void setMat4(const std::string& name, glm::mat4 matrix) const;
	void setVec3(const std::string& name, glm::vec3 vector) const;
	void setMat3(const std::string& name, glm::mat3 matrix) const;
	void setVec2(const std::string& name, glm::vec2 vector) const;
};

#endif // SHADER_HPP
