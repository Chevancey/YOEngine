#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "SOIL2/SOIL2.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"

/// The model class is used to load the model using the assimp library through mesh.

class Model
{
public:
	//Function with parameter of file path
	Model(GLchar* path);

	//void renderObj(Shader& shaderProgram, glm::vec3 pos, glm::vec3 scale, glm::vec3 angles);
	void Draw(Shader shader);

private:

	std::vector<Mesh> meshes;
	std::string directory;
	// For optimization
	std::vector<Texture> textures_loaded;

	//Assimp Model Loader
	void loadModel(std::string path);

	void processNode(aiNode* node, const aiScene* scene);

	Mesh processMesh(aiMesh* mesh, const aiScene* scene);

	std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);

	GLint TextureFromFile(const char* path, std::string directory);
};

