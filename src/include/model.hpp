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

class Model {
private:
	std::vector<Mesh> m_meshes;
	std::string m_directory;

	void loadModel(const std::string& path);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
	Texture loadMaterialTexture(aiMaterial* mat, aiTextureType type, std::string typeName);

public:
	Model(const std::string& path)
	{
		loadModel(path);
	}

	void draw(Shader& shader);
};

#endif