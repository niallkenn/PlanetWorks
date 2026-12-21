#include "model.hpp"
#include <iostream>

void Model::Draw(Shader& shader)
{
	for (int i = 0; i < m_meshes.size(); i++)
	{
		std::cout << "Calling mesh Draw..." << std::endl;

		m_meshes[i].Draw(shader);

		std::cout << "Finished mesh Draw!" << std::endl;
	}
}

void Model::loadModel(std::string path)
{
	Assimp::Importer import;
	const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);

	std::cout << "Model path: " << path << std::endl;

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cerr << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
		return;
	}

	std::cout << "Assimp loaded model successfully!" << std::endl;
	std::cout << "Meshes: " << scene->mNumMeshes << std::endl;
	std::cout << "Materials: " << scene->mNumMaterials << std::endl;

	m_directory = path.substr(0, path.find_last_of('/'));

	processNode(scene->mRootNode, scene);

	std::cout << "Processed meshes: " << m_meshes.size() << std::endl;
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

		if (mesh->mTextureCoords[0])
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

	if (mesh->mMaterialIndex >= 0)
	{
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
		
		textures.push_back(loadMaterialTexture(material, aiTextureType_DIFFUSE, "texture_diffuse"));
		textures.push_back(loadMaterialTexture(material, aiTextureType_SPECULAR, "texture_specular"));
	}

	std::cout << "Vertices: " << vertices.size() << std::endl;
	std::cout << "Indices: " << indices.size() << std::endl;

	return Mesh(vertices, indices, textures);
}

Texture Model::loadMaterialTexture(aiMaterial* mat, aiTextureType type, std::string typeName)
{
	aiString str;
	
	if (mat->GetTexture(type, 0, &str) != AI_SUCCESS)
	{
		return Texture("resources/textures/" + typeName + "_base.png", typeName);
	}

	Texture texture(
		m_directory + "/" + std::string(str.C_Str()),
		typeName
	);

	return texture;
}