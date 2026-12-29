#include "model.hpp"
#include <iostream>
#include <utility>

static bool texTypePresent(aiMaterial* mat, aiTextureType type)
{
	aiString str;
	return mat->GetTexture(type, 0, &str) == AI_SUCCESS;;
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
	
		vertex.Position = vector;

		if (mesh->HasNormals())
		{
			vector.x = mesh->mNormals[i].x;
			vector.y = mesh->mNormals[i].y;
			vector.z = mesh->mNormals[i].z;

			vertex.Normal = vector;
		}
		else
		{
			vertex.Normal = glm::vec3(0.0f);
		}

		if (mesh->HasTextureCoords(0))
		{
			glm::vec2 vec;

			vec.x = mesh->mTextureCoords[0][i].x;
			vec.y = mesh->mTextureCoords[0][i].y;

			vertex.TexCoords = vec;
		}
		else {
			vertex.TexCoords = glm::vec2(0.0f, 0.0f);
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

	float shininess;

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