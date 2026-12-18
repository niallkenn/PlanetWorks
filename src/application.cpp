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

constexpr float WINDOW_WIDTH = 1280.0f;
constexpr float WINDOW_HEIGHT = 720.0f;

void Application::CalculateDeltaTime()
{
	float currentTime = (float)glfwGetTime();

	m_deltaTime = currentTime - m_lastTime;
	m_lastTime = currentTime;
}

bool Application::Init()
{
	m_running = true;
	
	if (!m_window.Create(1280, 720, "PlanetWorks")) return false;

	m_deltaTime = 0.0f;
	m_lastTime = 0.0f;

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);

	return true;
}

void Application::Run()
{
	float vertices[] = {
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 1.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f, 1.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 1.0f, 0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f, 0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f, 0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 1.0f, 1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 1.0f, 0.0f
	};

	VertexArray va;
	VertexBuffer vb(vertices, 6 * 6 * 8 * sizeof(float));

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(2);
	layout.Push<float>(3);
	va.AddBuffer(vb, layout);

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();
	shader.use();

	Texture texture("resources/textures/monkeyFilled.png");

	shader.setInt("u_Texture", 0);

	while (m_running && !m_window.ShouldClose())
	{
		CalculateDeltaTime();

		if (m_window.mouse_moved)
		{
			glm::vec2 mousePos = m_window.mouse_position;

			float xoffset = mousePos.x - m_window.last_mouse_position.x;
			float yoffset = m_window.last_mouse_position.y - mousePos.y;

			m_window.last_mouse_position = glm::vec2(mousePos.x, mousePos.y);

			m_camera.ProcessMouseMovement(xoffset, yoffset);

			m_window.mouse_moved = false;
		}

		if (m_window.scroll_offset != 0.0f)
		{
			m_camera.ProcessMouseScroll(m_window.scroll_offset);
			m_window.scroll_offset = 0.0f;
		}

		ProcessInput();

		shader.use();
		va.Bind();

		glm::mat4 model = glm::mat4(1.0f);
		
		glm::mat4 view = m_camera.GetViewMatrix();

		glm::mat4 projection = glm::perspective(glm::radians(m_camera.Fov), WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);

		shader.setMat4("model", model);
		shader.setMat4("view", view);
		shader.setMat4("projection", projection);

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		texture.Bind();
		shader.setBool("hasTexture", true);

		glDrawArrays(GL_TRIANGLES, 0, 36);

		model = glm::scale(model, glm::vec3(70.0f));
		shader.setMat4("model", model);

		texture.Unbind();
		shader.setBool("hasTexture", false);

		glDrawArrays(GL_TRIANGLES, 0, 36);
		 
		m_window.Update();
	}
}

void Application::Shutdown()
{
	m_window.Destroy();
	m_running = false;
}

void Application::ProcessInput()
{
	if (m_window.IsKeyPressed(GLFW_KEY_W))
	{
		m_camera.MoveForward(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_S))
	{
		m_camera.MoveBackward(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_D))
	{
		m_camera.MoveRight(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_A))
	{
		m_camera.MoveLeft(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_SPACE))
	{
		m_camera.MoveUp(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_LEFT_ALT))
	{
		m_camera.MoveDown(m_deltaTime);
	}

	if (m_window.IsKeyPressed(GLFW_KEY_ESCAPE))
	{
		m_running = false;
	}
}
