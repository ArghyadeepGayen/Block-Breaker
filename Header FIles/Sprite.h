#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "iostream"
#include "Shader.h"
#include "Texture.h"

class Sprite
{
private:
	float lastTime;
	float currentTime;
	float dt;

	glm::vec2 position;
	glm::vec2 velocity;
	glm::vec2 acceleration;
	glm::mat4 mvp;
	glm::mat4 proj;

	GLFWwindow* window;
	Shader shader;
	unsigned int texture;
	const void* indices;
public:
	glm::mat4 trans = glm::mat4(1.0f);
	bool activeness = false;//Active = true, Passive = false

	Sprite(GLFWwindow* window, Shader shader, unsigned int texture, const void* indices, float time);
	void Time(float lastTime);
	void SpriteControls();
};

