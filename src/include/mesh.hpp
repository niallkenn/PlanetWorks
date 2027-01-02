#ifndef MESH_HPP
#define MESH_HPP

#include <vector>
#include "vertex.hpp"
#include "texture.hpp"
#include "vertexArray.hpp"
#include "vertexBuffer.hpp"
#include "indexBuffer.hpp"
#include "shader.hpp"
#include "material.hpp"

class Mesh {
private:
	VertexArray m_VAO;
	VertexBuffer m_VBO;
	IndexBuffer m_IBO;

public:
	Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures, float shininess, float emissionStrength);

	Mesh() = default;

	~Mesh() = default;

	Mesh(const Mesh& other) = delete;
	Mesh& operator=(const Mesh& other) = delete;

	Mesh(Mesh&& other) noexcept;
	Mesh& operator=(Mesh&& other) noexcept;

	void draw(Shader& shader, GLenum mode = GL_TRIANGLES);

	void updateBuffers(std::vector<Vertex> vertices, std::vector<unsigned int> indices);

	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	Material material;
};

#endif // MESH_HPP
