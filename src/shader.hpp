#ifndef SHADER_HPP
#define SHADER_HPP

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader
{
private:
	std::string readShaderCode(const char* path) const;
	unsigned int compileShader(GLenum type, const char* shaderCode) const;
	int getUniformLocation(const std::string& name) const;
public:
	// program ID
	unsigned int m_ID;
	const char* m_vertexPath;
	const char* m_fragmentPath;

	Shader(const char* vertexPath, const char* fragmentPath) : 
		m_ID(0), m_vertexPath(vertexPath), m_fragmentPath(fragmentPath) {}

	void use();
	bool build();

	// set uniform functions
	void setBool(const std::string& name, bool value) const;
	void setInt(const std::string& name, int value) const;
	void setFloat(const std::string& name, float value) const;
	void setMat4(const std::string& name, glm::mat4 matrix) const;
	void setVec3(const std::string& name, glm::vec3 vector) const;
	void setMat3(const std::string& name, glm::mat3 matrix) const;
};

#endif // SHADER_HPP
