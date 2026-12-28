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

Application::Application()
	: m_running(true), m_window(1280, 720, "PlanetWorks"), m_camera(), m_deltaTime(0.0f), m_lastTime(0.0f)
{
	glEnable(GL_DEPTH_TEST);
}

void Application::run()
{
	Shader shader("src/shaders/vertexShader.glsl", "src/shaders/fragmentShader.glsl");
	shader.build();

	Model earth("resources/models/planets/earth/planet.obj");
	Model sun("resources/models/planets/sun/sun.obj");

	glm::vec3 planetCenter(0.0f, 0.0f, 0.0f);

	m_camera.position = glm::vec3(0.0f , 0.0f, 110.0f);
	m_camera.movementSpeed = 5.0f;

	m_camera.setUpDirection(m_camera.position - planetCenter);

	while (m_running && !m_window.shouldClose())
	{
		calculateDeltaTime();

		if (m_window.mouseMoved)
		{
			glm::vec2 mousePos = m_window.mousePosition;

			float xoffset = mousePos.x - m_window.lastMousePosition.x;
			float yoffset = m_window.lastMousePosition.y - mousePos.y;

			m_window.lastMousePosition = glm::vec2(mousePos.x, mousePos.y);

			m_camera.processMouseMovement(xoffset, yoffset);

			m_window.mouseMoved = false;
		}

		if (m_window.scrollOffset != 0.0f)
		{
			m_camera.processMouseScroll(m_window.scrollOffset);
			m_window.scrollOffset = 0.0f;
		}

		processInput(planetCenter);

		shader.use();

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::scale(model, glm::vec3((100.0f) * 2));

		glm::mat4 view = m_camera.getViewMatrix();

		glm::mat4 projection = glm::perspective(glm::radians(m_camera.fov), WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 2000.0f);

		glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

		shader.setMat4("model", model);
		shader.setMat4("view", view);
		shader.setMat4("projection", projection);
		shader.setMat3("normalMatrix", normalMatrix);

		shader.setVec3("viewPos", m_camera.position);
		
		shader.setFloat("material.shininess", 0.4f * 128.0f);

		shader.setVec3("dirLight.direction", glm::normalize(glm::vec3(0.0f) - glm::vec3(800.0f, 0.0f, 0.0f)));
		shader.setVec3("dirLight.ambient", glm::vec3(0.2f));
		shader.setVec3("dirLight.diffuse", glm::vec3(0.7f));
		shader.setVec3("dirLight.specular", glm::vec3(0.4f));

		earth.draw(shader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(800.0f, 0.0f, 0.0f));
		model = glm::scale(model, glm::vec3(60.0f));

		normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

		shader.setMat4("model", model);
		shader.setMat3("normalMatrix", normalMatrix);
		shader.setFloat("material.emission_strength", 1.0f);

		sun.draw(shader);

		m_window.update();
	}
}

void Application::processInput(const glm::vec3& planetCenter)
{
	if (m_window.isKeyPressed(GLFW_KEY_W))
	{
		m_camera.moveForwardOnSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_S))
	{
		m_camera.moveBackwardOnSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_D))
	{
		m_camera.moveRightOnSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_A))
	{
		m_camera.moveLeftOnSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_SPACE))
	{
		m_camera.moveUpFromSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_LEFT_ALT))
	{
		m_camera.moveDownToSphere(m_deltaTime, planetCenter);
	}

	if (m_window.isKeyPressed(GLFW_KEY_ESCAPE))
	{
		m_running = false;
	}

}

void Application::calculateDeltaTime()
{
	float currentTime = (float)glfwGetTime();

	m_deltaTime = currentTime - m_lastTime;
	m_lastTime = currentTime;
}