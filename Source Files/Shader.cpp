#include "Shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const std::string& filepath)
{
	ShaderType shaderSrc = ParseShader(filepath);
	mRendererID = CreateShader(shaderSrc.VertexShader, shaderSrc.FragmentShader);

	std::cout << shaderSrc.VertexShader << std::endl;
	std::cout << shaderSrc.FragmentShader << std::endl;
}

void Shader::Bind()
{
	glUseProgram(mRendererID);
}

ShaderType Shader::ParseShader(const std::string& filepath)
{
	enum class type { NONE = -1, VERTEX = 0, FRAGMENT = 1 };
	std::ifstream source(filepath);

	if (!source.is_open())
	{
		std::cout << "Failed to open the file" << std::endl;
	}

	std::string line;
	std::stringstream ss[2];

	type shader = type::NONE;
	while (getline(source, line))
	{
		if (line.find("#shader") != std::string::npos)
		{
			if (line.find("vertex") != std::string::npos)
				shader = type::VERTEX;
			else if (line.find("fragment") != std::string::npos)
				shader = type::FRAGMENT;
		}
		else
			ss[(int)shader] << line << std::endl;
	}

	return { ss[0].str(), ss[1].str() };
}

unsigned int Shader::CompileShader(const unsigned int type, const std::string& source)
{
	unsigned int shader = glCreateShader(type);
	const char* srcStr = source.c_str();
	glShaderSource(shader, 1, &srcStr, nullptr);
	glCompileShader(shader);

	int compStat;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compStat);

	if (compStat == GL_FALSE)
	{
		int length;

		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
		char* message = (char*)alloca(length * sizeof(char));
		glGetShaderInfoLog(shader, length, &length, message);

		std::cout << "Error in ";
		std::cout << (type == GL_VERTEX_SHADER) ? "Vertex " : "Fragment ";
		std::cout << "Shader! " << std::endl;
		std::cout << "Error : ";
		std::cout << message << std::endl;

		glDeleteShader(shader);
		return 0;
	}
	return shader;
}

unsigned int Shader::CreateShader(const std::string& vertexSource, const std::string& fragmentSource)
{
	unsigned int shader = glCreateProgram();
	unsigned int vertShad = CompileShader(GL_VERTEX_SHADER, vertexSource);
	unsigned int fragShad = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

	glAttachShader(shader, vertShad);
	glAttachShader(shader, fragShad);
	glLinkProgram(shader);
	glValidateProgram(shader);

	glDeleteShader(vertShad);
	glDeleteShader(fragShad);

	return shader;
}

void Shader::Uniform(const std::string& uniform, float v1, float v2, float v3, float v4)
{
	glUniform4f(glGetUniformLocation(mRendererID, uniform.c_str()), v1, v2, v3, v4);
}

void Shader::Uniform(const std::string& uniform, unsigned int i)
{
	glUniform1i(glGetUniformLocation(mRendererID, uniform.c_str()), i);
}

