#include "model.hpp"
#include <iostream>
#include <utility>
#define GLM_ENABLE_EXPERIMENTAL	
#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtx/quaternion.hpp>

static bool texTypePresent(aiMaterial* mat, aiTextureType type)
{
	aiString str;
	return mat->GetTexture(type, 0, &str) == AI_SUCCESS;;
}

Model::Model(const std::string& path)
	: m_meshes(), m_directory(), m_modelMatrix(glm::mat4(1.0f)), m_normalMatrix(glm::mat3(1.0f)), m_translation(glm::vec3(0.0f)), 
	m_rotation(glm::vec3(0.0f)), m_scale(glm::vec3(1.0f)), m_quaternion(glm::quat(1.0f, 0.0f, 0.0f, 0.0f))
{
	clearAll();
	updateMatrices();
	loadModel(path);
}

void Model::draw(Shader& shader)
{
	for (int i = 0; i < m_meshes.size(); i++)
	{
		m_meshes[i].draw(shader);
	}
}

void Model::loadModel(const std::string& path)
{
	Assimp::Importer import;
	const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cerr << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
		return;
	}

	m_directory = path.substr(0, path.find_last_of('/'));

	processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode* node, const aiScene* scene)
{
	for (unsigned int i = 0; i < node->mNumMeshes; i++)
	{
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		m_meshes.push_back(processMesh(mesh, scene));
	}

	for (unsigned int i = 0; i < node->mNumChildren; i++)
	{
		processNode(node->mChildren[i], scene);
	}
}

Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	std::vector<Texture> textures;

	for (unsigned int i = 0; i < mesh->mNumVertices; i++)
	{
		Vertex vertex;

		glm::vec3 vector;

		vector.x = mesh->mVertices[i].x;
		vector.y = mesh->mVertices[i].y;
		vector.z = mesh->mVertices[i].z;
	
		vertex.position = vector;

		if (mesh->HasNormals())
		{
			vector.x = mesh->mNormals[i].x;
			vector.y = mesh->mNormals[i].y;
			vector.z = mesh->mNormals[i].z;

			vertex.normal = vector;
		}
		else
		{
			vertex.normal = glm::vec3(0.0f);
		}

		if (mesh->HasTextureCoords(0))
		{
			glm::vec2 vec;

			vec.x = mesh->mTextureCoords[0][i].x;
			vec.y = mesh->mTextureCoords[0][i].y;

			vertex.texCoords = vec;
		}
		else {
			vertex.texCoords = glm::vec2(0.0f, 0.0f);
		}

		vertices.push_back(vertex);
	}

	for (unsigned int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
		{
			indices.push_back(face.mIndices[j]);
		}
	}

	float shininess = 1.0f;

	if (mesh->mMaterialIndex < scene->mNumMaterials)
	{
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

		if (texTypePresent(material, aiTextureType_DIFFUSE))
		{
			textures.push_back(loadMaterialTexture(material, aiTextureType_DIFFUSE, "texture_diffuse"));
		}

		if (texTypePresent(material, aiTextureType_SPECULAR))
		{
			textures.push_back(loadMaterialTexture(material, aiTextureType_SPECULAR, "texture_specular"));
		}

		if (texTypePresent(material, aiTextureType_EMISSIVE))
		{
			textures.push_back(loadMaterialTexture(material, aiTextureType_EMISSIVE, "texture_emission"));
		}

		material->Get(AI_MATKEY_SHININESS, shininess);
	}

	float emissionStrength = 1.0f;

	return Mesh(std::move(vertices), std::move(indices), std::move(textures), shininess, emissionStrength);
}

Texture Model::loadMaterialTexture(aiMaterial* mat, aiTextureType type, std::string typeName)
{
	aiString str;

	mat->GetTexture(type, 0, &str);

	return Texture(
		m_directory + "/" + std::string(str.C_Str()),
		typeName
	);
}

void Model::setTranslation(const glm::vec3& translation)
{
	m_translation = translation;
}

void Model::setRotation(const glm::vec3& rotation)
{
	m_rotation = rotation;

	m_quaternion =  glm::angleAxis(rotation.z, glm::vec3(0, 0, 1)) *
					glm::angleAxis(rotation.y, glm::vec3(0, 1, 0)) *
					glm::angleAxis(rotation.x, glm::vec3(1, 0, 0));
}

void Model::setRotation(const glm::quat& rotation)
{
	m_quaternion = glm::normalize(rotation);
}

void Model::setScale(const glm::vec3& scale)
{
	m_scale = scale;
}

void Model::clearTranslation()
{
	m_translation = glm::vec3(0.0f);
}

void Model::clearRotation()
{
	m_rotation = glm::vec3(0.0f);
}

void Model::clearScale()
{
	m_scale = glm::vec3(1.0f);
}

void Model::clearAll()
{
	clearTranslation();
	clearRotation();
	clearScale();
	m_modelMatrix = glm::mat4(1.0f);
	m_normalMatrix = glm::mat3(1.0f);
}

void Model::updateMatrices()
{
	m_modelMatrix = glm::mat4(1.0f);

	m_modelMatrix = glm::translate(m_modelMatrix, m_translation);

	m_modelMatrix *= glm::mat4_cast(m_quaternion);
	
	m_modelMatrix = glm::scale(m_modelMatrix, m_scale);

	m_normalMatrix = glm::transpose(glm::inverse(glm::mat3(m_modelMatrix)));
}

void Model::bind(Shader& shader)
{
	shader.setMat4("model", m_modelMatrix);
	shader.setMat3("normalMatrix", m_normalMatrix);
}