#ifndef MODEL_HPP
#define MODEL_HPP

#include "shader.hpp"
#include <vector>
#include "mesh.hpp"
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "texture.hpp"		
#include <glm/gtc/quaternion.hpp>

class Model {
private:
	std::vector<Mesh> m_meshes;
	std::string m_directory;

	glm::mat4 m_modelMatrix;
	glm::mat3 m_normalMatrix;

	glm::vec3 m_translation;
	glm::vec3 m_rotation;
	glm::vec3 m_scale;

	glm::quat m_quaternion;

	void loadModel(const std::string& path);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
	Texture loadMaterialTexture(aiMaterial* mat, aiTextureType type, std::string typeName);

public:
	Model(const std::string& path);

	~Model() = default;

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	Model(Model&&) = default;
	Model& operator=(Model&&) = default;

	void draw(Shader& shader);

	void setTranslation(const glm::vec3& translation);
	void setRotation(const glm::vec3& rotation);
	void setRotation(const glm::quat& rotation);
	void setScale(const glm::vec3& scale);

	void clearTranslation();
	void clearRotation();
	void clearScale();
	void clearAll();

	void updateMatrices();
	void bind(Shader& shader);

	inline glm::mat4 getModelMatrix() const
	{
		return m_modelMatrix;
	}
};

#endif