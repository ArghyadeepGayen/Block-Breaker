#include "Sprite.h"

Sprite::Sprite(GLFWwindow* window, Shader shader, unsigned int texture, const void* indices, float time)
	:window(window), shader(shader), texture(texture), indices(indices) 
{
	trans = glm::translate(trans, glm::vec3(45.0f, 3.0f, 0.0f));
	proj = glm::ortho(0.0f, 100.0f, 0.0f, 100.0f, 0.0f, 100.0f);
	lastTime = time;

	velocity.x = 60.0f;
	position.x = 45.0f;
}

void Sprite::SpriteControls()
{
	int n = 1;
	currentTime = glfwGetTime();
	dt = currentTime - lastTime;

	if(activeness == true)
	{
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			float x = 0.0f;
			x -= dt * velocity.x;
			if (!(position.x <= 12.5f))
			{
				position.x += x;
				trans = glm::translate(trans, glm::vec3(x, 0.0f, 0.0f));
			}
			std::cout << position.x << std::endl;
		}

		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			float x = 0.0f;
			x += dt * velocity.x;
			if (!(position.x >= 87.5f))
			{
				position.x += x;
				trans = glm::translate(trans, glm::vec3(x, 0.0f, 0.0f));
			}
			std::cout << position.x << std::endl;
		}
	}

	else
	{
		float x = 0.0f;
		x += n * dt * velocity.x;
		position.x += x;
		std::cout << position.x << std::endl;

		if (position.x <= 12.5 || position.x >= 87.5f)
			n *= -1;

		trans = glm::translate(trans, glm::vec3(x, 0.0f, 0.0f));
	}

	lastTime = currentTime;

	mvp = proj * trans;
	glUniformMatrix4fv(glGetUniformLocation(shader.mRendererID, "mvp"), 1, GL_FALSE, glm::value_ptr(mvp));
	glBindTexture(GL_TEXTURE_2D, texture);
	shader.Bind();
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, indices);
}