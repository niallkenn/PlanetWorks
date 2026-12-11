#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include "application.hpp"
#include "window.hpp"
#include "shader.hpp"
#include "vertexArray.hpp"
#include "vertexBuffer.hpp"
#include "indexBuffer.hpp"
#include "texture.hpp"

bool Application::Init()
{
	m_running = true;
	
	if (!m_window.Create(1280, 720, "PlanetWorks")) return false;

	return true;
}

void Application::Run()
{
	float vertices[] = {
		-0.5f, 0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.0f, 0.0f,
		0.5f, -0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, 1.0f, 1.0f
	};

	unsigned int indices[] = {
		0, 1, 2,
		2, 3, 0
	};

	VertexArray va;
	VertexBuffer vb(vertices, 4 * 4 * sizeof(float));

	VertexBufferLayout layout;
	layout.Push<float>(2);
	layout.Push<float>(2);
	va.AddBuffer(vb, layout);

	IndexBuffer ib(indices, 6);

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();
	shader.use();

	Texture texture("resources/textures/monkey.png");
	texture.Bind();

	shader.setInt("u_Texture", 0);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glm::mat4 transform = glm::mat4(1.0f);
	

	shader.setMat4("transform", transform);

	while (m_running && !m_window.ShouldClose())
	{
		m_window.ProcessInput();

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		shader.use();
		va.Bind();
		ib.Bind();

		transform = glm::mat4(1.0f);

		float scaleValue = 0.2;
		glm::vec2 translateValue = glm::vec2(0.5 * cos(glm::radians(glfwGetTime() * 50)), 0.5 * sin(glm::radians(glfwGetTime() * 50)));
		float rotateValue = (float)(glfwGetTime());

		transform = glm::translate(transform, glm::vec3(translateValue, 0));
		transform = glm::rotate(transform, (float)(glfwGetTime() * 3), glm::vec3(0.0, 0.0, 1.0));
		transform = glm::scale(transform, glm::vec3(scaleValue, scaleValue, scaleValue));
		std::cout << glfwGetTime() << std::endl;

		shader.setMat4("transform", transform);

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
		 
		m_window.Update();
	}
}

void Application::Shutdown()
{
	m_window.Destroy();
	m_running = false;
}