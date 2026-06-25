#pragma once

#include <string>

struct ShaderType
{
	std::string VertexShader;
	std::string FragmentShader;
};

class Shader
{
private:
public:
	unsigned int mRendererID;

	ShaderType ParseShader(const std::string& filepath);
	unsigned int CompileShader(const unsigned int type, const std::string& source);
	unsigned int CreateShader(const std::string& vertexSource, const std::string& fragmentSource);

	void Uniform(const std::string& uniform, float v1, float v2, float v3, float v4);
	void Uniform(const std::string& uniform, unsigned int i);

	Shader(const std::string& filepath);
	void Bind();
};

