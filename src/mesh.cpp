#include "mesh.hpp"
#include "vertexBufferLayout.hpp"
#include <iostream>
 
Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
	: m_VAO(), m_VBO(&vertices[0], (unsigned int)(vertices.size() * sizeof(Vertex))), m_IBO(&indices[0], (unsigned int)(indices.size() * sizeof(unsigned int))),
		vertices(vertices), indices(indices), textures(textures)
{
	m_VAO.Bind();
	m_VBO.Bind();
	m_IBO.Bind();

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(3);
	layout.Push<float>(2);
	
	m_VAO.AddBuffer(m_VBO, layout);

	m_VAO.Unbind();
}

void Mesh::Draw(const Shader& shader)
{
	for (int i = 0; i < textures.size(); i++)
	{
		std::string name = textures[i].Type;

		if (name == "texture_diffuse")
			(void)0; // lazy
		else if (name == "texture_specular")
			(void)0; // lazy
		else std::cerr << "ERROR::MESH::DRAW::INVALID_TEXTURE_TYPE" << std::endl;

		shader.setInt(("material." + name).c_str(), i);

		textures[i].Bind(i);
	}

	m_VAO.Bind();
	glDrawElements(GL_TRIANGLES, (unsigned int)(indices.size()), GL_UNSIGNED_INT, 0);
	m_VAO.Unbind();
}