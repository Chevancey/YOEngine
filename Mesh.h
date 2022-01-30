#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "assimp/types.h"

#include "Shader.h"


struct Vertex
{
	// Position
	glm::vec3 Position;
	// Normal
	glm::vec3 Normal;
	// TexCoords
	glm::vec2 TexCoords;
};

/// The mesh headerfile contains 2 structures and one class. Vertex structure is holds positions, normal and texCoords. Texture structure holds id of texture, type of texture, and its path. The mesh contains vertex buffer object, vertex array object and EBO (for indices). Functions serve to find path and draws textures to the right coordinates.  

struct Texture
{
	GLuint id;
	std::string type;
	aiString path;
};

class Mesh
{
public:
	
	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;
	std::vector<Texture> textures;

	//Constructor function
	Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices, std::vector<Texture> textures);

	// Render the mesh
	void Draw(Shader shader);

private:
	//  Render data
	GLuint VAO, VBO, EBO;
	
	// Initializes all the buffer objects/arrays
	void setupMesh();
};

