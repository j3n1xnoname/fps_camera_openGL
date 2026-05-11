#pragma once

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader 
{
public:
	static Shader fromFile(const char* vertexPath, const char* fragmentPath);
	static Shader fromSource(const char* vertexShaderCode, const char* fragmentShaderCode);

	void use();

	void setBool(const std::string& name, const bool value) const;
	void setInt(const std::string& name, const int value) const;
	void setFloat(const std::string& name, const float value) const;
	void setMat4(const std::string& name, const glm::mat4& value) const;

	//~Shader();

	unsigned int ID;
private:
	Shader() = default;
};
