#include "mesh.hpp"
#include "vertexBufferLayout.hpp"
#include <iostream>
#include <utility>
 
Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures, float shininess, float emissionStrength)
	: m_VAO(),
	m_VBO(vertices.data(), (unsigned int)(vertices.size() * sizeof(Vertex))),
	m_IBO(indices.data(), (unsigned int)(indices.size())),
	vertices(std::move(vertices)),
	indices(std::move(indices)),
	material(std::move(textures), shininess, emissionStrength)
{
	if (this->vertices.empty() || this->indices.empty())
	{
		std::cerr << "ERROR::MESH::EMPTY_VERTEX_OR_INDEX_DATA" << std::endl;
		return;
	}

	m_VAO.bind();
	m_VBO.bind();
	m_IBO.bind();

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(3);
	layout.Push<float>(2);
	
	m_VAO.addBuffer(m_VBO, layout);

	m_VAO.unbind();
}

Mesh::Mesh(Mesh&& other) noexcept
	: m_VAO(std::move(other.m_VAO)), m_VBO(std::move(other.m_VBO)), m_IBO(std::move(other.m_IBO)),
		vertices(std::move(other.vertices)), indices(std::move(other.indices)),
		material(std::move(other.material))
{
	
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
	if (this != &other)
	{
		m_VAO = std::move(other.m_VAO);
		m_VBO = std::move(other.m_VBO);
		m_IBO = std::move(other.m_IBO);
		vertices = std::move(other.vertices);
		indices = std::move(other.indices);
		material = std::move(other.material);
	}

	return *this;
}


void Mesh::draw(Shader& shader, GLenum mode)
{
	material.bind(shader);

	m_VAO.bind();
	glDrawElements(mode, (unsigned int)(indices.size()), GL_UNSIGNED_INT, 0);
	m_VAO.unbind();
}

void Mesh::updateBuffers(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
{
	this->vertices = std::move(vertices);
	this->indices = std::move(indices);

	VertexBuffer newVBO(this->vertices.data(), static_cast<unsigned int>(this->vertices.size() * sizeof(Vertex)));
	IndexBuffer newIBO(this->indices.data(), static_cast<unsigned int>(this->indices.size()));

	m_VBO = std::move(newVBO);
	m_IBO = std::move(newIBO);

	m_VAO.bind();
	m_VBO.bind();
	m_IBO.bind();

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(3);
	layout.Push<float>(2);

	m_VAO.addBuffer(m_VBO, layout);

	m_VAO.unbind();
}
