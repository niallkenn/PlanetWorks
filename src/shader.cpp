#include <fstream>
#include <iostream>
#include <sstream>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include "shader.hpp"

Shader::Shader(const char* vertexPath, const char* fragmentPath)
	: m_ID(0), m_vertexPath(vertexPath), m_fragmentPath(fragmentPath)
{

}

Shader::~Shader()
{
	if (m_ID != 0)
		glDeleteProgram(m_ID);
}

Shader::Shader(Shader&& other) noexcept
	: m_ID(other.m_ID), m_vertexPath(other.m_vertexPath), m_fragmentPath(other.m_fragmentPath)
{
	other.m_ID = 0;
	other.m_vertexPath = nullptr;
	other.m_fragmentPath = nullptr;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
	if (this != &other)
	{
		if (m_ID != 0)
			glDeleteProgram(m_ID);

		m_ID = other.m_ID;
		m_vertexPath = other.m_vertexPath;
		m_fragmentPath = other.m_fragmentPath;

		other.m_ID = 0;
		other.m_vertexPath = nullptr;
		other.m_fragmentPath = nullptr;
	}

	return *this;
}

int Shader::getUniformLocation(const std::string& name) const
{
	return glGetUniformLocation(m_ID, name.c_str());
}

std::string Shader::readShaderCode(const char* path) const
{
	std::ifstream shaderFile;

	shaderFile.open(path);
	
	if (!shaderFile)
	{
		std::cerr << "ERROR::SHADER::FILE_OPEN_FAIL" << std::endl;
		return "";
	}

	std::stringstream shaderStream;

	shaderStream << shaderFile.rdbuf();	

	shaderFile.close();

	std::string returnString = shaderStream.str();

	return returnString;
}

unsigned int Shader::compileShader(GLenum type, const char* shaderCode) const
{
	if ((type != GL_VERTEX_SHADER) && (type != GL_FRAGMENT_SHADER)) return 0;

	unsigned int shader;
	int success;
	char infoLog[512];

	shader = glCreateShader(type);
	glShaderSource(shader, 1, &shaderCode, NULL);
	glCompileShader(shader);

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::" << (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT") << "::COMPILATION_FAILED\n"
			<< infoLog << std::endl;
		return 0;
	}

	return shader;
}

void Shader::use()
{
	glUseProgram(m_ID);
}

bool Shader::build()
{
	// Read in files

	std::string vShaderCodeStr = readShaderCode(m_vertexPath);
	std::string fShaderCodeStr = readShaderCode(m_fragmentPath);
	
	const char* vShaderCode = vShaderCodeStr.c_str();
	const char* fShaderCode = fShaderCodeStr.c_str();

	unsigned int vertex = compileShader(GL_VERTEX_SHADER, vShaderCode);
	unsigned int fragment = compileShader(GL_FRAGMENT_SHADER, fShaderCode);

	if (!vertex || !fragment) return false;

	m_ID = glCreateProgram();

	glAttachShader(m_ID, vertex);
	glAttachShader(m_ID, fragment);

	glLinkProgram(m_ID);

	int success;
	char infoLog[512];

	glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(m_ID, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
		return false;
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);

	return true;
}

void Shader::setBool(const std::string& name, bool value) const
{
	glUniform1i(getUniformLocation(name), (int)value);
}

void Shader::setInt(const std::string& name, int value) const
{
	glUniform1i(getUniformLocation(name), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
	glUniform1f(getUniformLocation(name), value);
}

void Shader::setMat4(const std::string& name, glm::mat4 matrix) const
{
	glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setVec3(const std::string& name, glm::vec3 vector) const
{
	glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(vector));
}

void Shader::setMat3(const std::string& name, glm::mat3 matrix) const
{
	glUniformMatrix3fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setVec2(const std::string& name, glm::vec2 vector) const
{
	glUniform2fv(getUniformLocation(name), 1, glm::value_ptr(vector));
}