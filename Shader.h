#pragma once
#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Shader
{
public:
	GLuint Program;
	// instance of 3 shaders (vertex/fragment/geometry) within one shaderProgram
	Shader(const GLchar* vertexPath, const GLchar* fragmentPath, const GLchar* geometryPath = nullptr);

	void Use();

	//------------------------------------------------------------------------------------
	void setMat4(const std::string& name, const glm::mat4& mat);
	//------------------------------------------------------------------------------------
	void setInt(const std::string& name, int value);
	//------------------------------------------------------------------------------------
	void setFloat(const std::string& name, float value);
	//------------------------------------------------------------------------------------
	void setVec3(const std::string& name, const glm::vec3& value);
	void setVec3(const std::string& name, float x, float y, float z);
	//------------------------------------------------------------------------------------
};

#endif