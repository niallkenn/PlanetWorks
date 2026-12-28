#include "mesh.hpp"
#include "vertexBufferLayout.hpp"
#include <iostream>
#include <utility>
 
Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
	: m_VAO(), 
	  m_VBO(vertices.data(), (unsigned int)(vertices.size() * sizeof(Vertex))), 
	  m_IBO(indices.data(), (unsigned int)(indices.size())),
	  vertices(std::move(vertices)),
	  indices(std::move(indices)), 
	  textures(std::move(textures))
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
		textures(std::move(other.textures))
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
		textures = std::move(other.textures);
	}

	return *this;
}


void Mesh::draw(const Shader& shader)
{
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		std::string name = textures[i].type;

		if (name == "texture_diffuse")
			(void)0; // lazy
		else if (name == "texture_specular")
			(void)0; // lazy
		else if (name == "texture_emission")
			(void)0; // hahaha fuck
		else std::cerr << "ERROR::MESH::DRAW::INVALID_TEXTURE_TYPE" << std::endl;

		shader.setInt(("material." + name).c_str(), i);

		textures[i].bind(i);
	}

	m_VAO.bind();
	glDrawElements(GL_TRIANGLES, (unsigned int)(indices.size()), GL_UNSIGNED_INT, 0);
	m_VAO.unbind();
}