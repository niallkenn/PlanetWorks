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
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
	};

	VertexArray va;
	VertexBuffer vb(vertices, 6 * 6 * 5 * sizeof(float));

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(2);
	va.AddBuffer(vb, layout);

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();
	shader.use();

	Texture texture("resources/textures/monkeyFilled.png");
	texture.Bind();

	shader.setInt("u_Texture", 0);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);

	glm::mat4 transform = glm::mat4(1.0f);
	

	shader.setMat4("transform", transform);

	while (m_running && !m_window.ShouldClose())
	{
		m_window.ProcessInput();

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader.use();
		va.Bind();

		// sun
		glm::mat4 view = glm::mat4(1.0f);
		view = glm::lookAt(glm::vec3(-9.0f, 9.0f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(45.0f), (float)((float)1280 / (float)720), 0.1f, 100.0f);

		shader.setMat4("view", view);
		shader.setMat4("projection", projection);

		glm::mat4 sunModel = glm::mat4(1.0f);

		sunModel = glm::rotate(sunModel, -(float)glfwGetTime() * 1.8f, glm::vec3(0.0, 1.0, 0.0));

		shader.setMat4("model", sunModel);

		glDrawArrays(GL_TRIANGLES, 0, 36);

		glm::mat4 planetModel = glm::mat4(1.0f);
		// Step B: Rotate the translated planet around the world origin (0,0,0) -> ORBIT!
		planetModel = glm::rotate(planetModel, (float)glfwGetTime() * 1.5f, glm::vec3(0.0f, 1.0f, 0.0f));
		// Step A: Push the planet out to its orbital radius first
		planetModel = glm::translate(planetModel, glm::vec3(4.0f, 0.0f, 0.0f));

		// Save this matrix BEFORE scaling/spinning the planet on its own axis!
		glm::mat4 planetOrbitCenter = planetModel;

		// Spin and scale the planet itself
		planetModel = glm::rotate(planetModel, glm::radians((float)glfwGetTime() * -50.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		planetModel = glm::scale(planetModel, glm::vec3(0.5f));
		shader.setMat4("model", planetModel);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		// 2. MOON
		// Start directly from the planet's position in space!
		glm::mat4 moonModel = planetOrbitCenter;
		moonModel = glm::rotate(moonModel, -(float)glfwGetTime() * 8.0f, glm::vec3(0.0f, 1.0f, 0.0f));
		moonModel = glm::translate(moonModel, glm::vec3(1.2f, 0.0f, 0.0f));
		moonModel = glm::scale(moonModel, glm::vec3(0.2f));
		shader.setMat4("model", moonModel);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		 
		m_window.Update();
	}
}

void Application::Shutdown()
{
	m_window.Destroy();
	m_running = false;
}