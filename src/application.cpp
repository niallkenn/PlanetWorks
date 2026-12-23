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
#include "model.hpp"

constexpr float WINDOW_WIDTH = 1280.0f;
constexpr float WINDOW_HEIGHT = 720.0f;

void Application::calculateDeltaTime()
{
	float currentTime = (float)glfwGetTime();

	m_deltaTime = currentTime - m_lastTime;
	m_lastTime = currentTime;
}

Application::Application()
	: m_running(true), m_window(1280, 720, "PlanetWorks"), m_camera(), m_deltaTime(0.0f), m_lastTime(0.0f)
{
	glEnable(GL_DEPTH_TEST);
}

void Application::run()
{
	Shader shader("src/shaders/vertexShader.glsl", "src/shaders/fragmentShader.glsl");
	shader.build();

	Model monkey("resources/models/monkey/monkey.obj");

	glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

	shader.use();
	shader.setVec3("pointLights[0].position", lightPos);

	while (m_running && !m_window.shouldClose())
	{
		calculateDeltaTime();

		if (m_window.mouseMoved)
		{
			glm::vec2 mousePos = m_window.mousePosition;

			float xoffset = mousePos.x - m_window.lastMousePosition.x;
			float yoffset = m_window.lastMousePosition.y - mousePos.y;

			m_window.lastMousePosition = glm::vec2(mousePos.x, mousePos.y);

			m_camera.ProcessMouseMovement(xoffset, yoffset);

			m_window.mouseMoved = false;
		}

		if (m_window.scrollOffset != 0.0f)
		{
			m_camera.ProcessMouseScroll(m_window.scrollOffset);
			m_window.scrollOffset = 0.0f;
		}

		processInput();

		shader.use();

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::scale(model, glm::vec3(0.5f));

		glm::mat4 view = m_camera.GetViewMatrix();

		glm::mat4 projection = glm::perspective(glm::radians(m_camera.Fov), WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);

		glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

		shader.setMat4("model", model);
		shader.setMat4("view", view);
		shader.setMat4("projection", projection);
		shader.setMat3("normalMatrix", normalMatrix);

		shader.setVec3("viewPos", m_camera.Position);
		
		shader.setFloat("material.shininess", 0.4f * 128.0f);

		shader.setVec3("dirLight.direction", glm::vec3(0.0f, 0.0f, -1.0f));
		shader.setVec3("dirLight.ambient", glm::vec3(0.2f));
		shader.setVec3("dirLight.diffuse", glm::vec3(0.7f));
		shader.setVec3("dirLight.specular", glm::vec3(1.0f));

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		monkey.draw(shader);

		m_window.update();
	}
}

void Application::processInput()
{
	if (m_window.isKeyPressed(GLFW_KEY_W))
	{
		m_camera.MoveForward(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_S))
	{
		m_camera.MoveBackward(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_D))
	{
		m_camera.MoveRight(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_A))
	{
		m_camera.MoveLeft(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_SPACE))
	{
		m_camera.MoveUp(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_LEFT_ALT))
	{
		m_camera.MoveDown(m_deltaTime);
	}

	if (m_window.isKeyPressed(GLFW_KEY_ESCAPE))
	{
		m_running = false;
	}
}
