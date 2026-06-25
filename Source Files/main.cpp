#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "VertexBuffer.h"
#include "ElementBuffer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "Sprite.h"
#include "Texture.h"

#include <chrono>
#include <iostream>

const char* Title = "OpenGL Game Engine";
const unsigned int width = 700;
const unsigned int height = 700;

int main()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, Title, NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	if (!window)
	{
		std::cout << "Window failed to initialize" << std::endl;
		return -1;
	}

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "GLAD failed to intialize" << std::endl;
		return -1;
	}

	glViewport(0, 0, width, height);

	float vertices[] =
	{
		// positions // colors // texture coords
		12.5f,  2.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
		12.5f, -2.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
	   -12.5f, -2.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // bottom left
	   -12.5f,  2.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top left
	};

	float vertices1[] =
	{
		// positions // colors // texture coords
		2.5f,  2.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
		2.5f, -2.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
	   -2.5f, -2.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // bottom left
	   -2.5f,  2.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top left
	};

	unsigned int indices[] =
	{
		0, 1, 2,
		2, 3, 0
	};

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	ElementBuffer EBO(sizeof(indices), indices);
	EBO.Bind();

	Shader shader("Resources/shaders/basic.shader");
	shader.Bind();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Texture texture;
	unsigned int ballTex = texture.GenTexture("Resources/textures/Ball.png", 0);
	unsigned int paddleTex = texture.GenTexture("Resources/textures/Paddle.png", 0);

	glm::mat4 trans = glm::mat4(1.0f);
	trans = glm::translate(trans, glm::vec3(45.0f, 10.0f, 0.0f));
//	trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
//	trans = glm::scale(trans, glm::vec3(0.5f, 0.5f, 0.5f));
	glm::mat4 proj = glm::ortho(0.0f, 100.0f, 0.0f, 100.0f, 0.0f, 100.0f);
//	glUniformMatrix4fv(glGetUniformLocation(shader.mRendererID, "project"), 1, GL_FALSE, glm::value_ptr(proj));
	glm::mat4 mvp;

	int frameCount = 0;

	float lastTime = glfwGetTime();
	float dt = 0.0f;
	float velocity = 60.0f;
	float pos = 45.0f;

	Sprite paddle(window, shader, paddleTex, indices, lastTime);
	paddle.activeness = true;

	Sprite ball(window, shader, ballTex, indices, lastTime);

	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.4f, 0.6f, 0.7f, 1.0f);

 		shader.Uniform("texture1", 0);
		shader.Uniform("texture2", 0);

		frameCount++;
		float currentTime = glfwGetTime();
		dt = currentTime - lastTime;

//		trans = glm::rotate(trans, glm::radians(-5.0f), glm::vec3(0.0f, 0.0f, 1.0f));

//		if (dt >= 1.0f)
//		{
//			std::cout << "FPS: " << frameCount << std::endl;
//			frameCount = 0;
//			lastTime = currentTime;
//		}

		VertexBuffer VBO(sizeof(vertices), vertices);

		unsigned int VAO;
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (const void*)(3 * sizeof(float)));

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (const void*)(6 * sizeof(float)));

		paddle.SpriteControls();

		VertexBuffer VBO1(sizeof(vertices1), vertices1);

		unsigned int VAO1;
		glGenVertexArrays(1, &VAO1);
		glBindVertexArray(VAO1);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (const void*)(3 * sizeof(float)));

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (const void*)(6 * sizeof(float)));

		ball.SpriteControls();
	//	ball.trans = glm::translate(trans, glm::vec3(0.0f, 3.0f, 0.0f));

		/*{
			trans = glm::translate(trans, glm::vec3(20.0f, 20.0f, 0.0f));
			mvp = proj * trans;
			glUniformMatrix4fv(glGetUniformLocation(shader.mRendererID, "mvp"), 1, GL_FALSE, glm::value_ptr(mvp));
			glBindTexture(GL_TEXTURE_2D, ballTex);
			shader.Bind();
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, indices);


			trans = glm::translate(trans, glm::vec3(-20.0f, -20.0f, 0.0f));
		}*/

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}