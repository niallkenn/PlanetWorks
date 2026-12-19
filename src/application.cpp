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
		// positions          // normals           // texture coords
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
	};

	VertexArray va;
	VertexBuffer vb(vertices, 6 * 6 * 8 * sizeof(float));

	VertexBufferLayout layout;
	layout.Push<float>(3);
	layout.Push<float>(3);
	layout.Push<float>(2);
	va.AddBuffer(vb, layout);

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();

	Shader lightShader("src/vertexShader.glsl", "src/lightFragmentShader.glsl");
	lightShader.build();

	Texture texture("resources/textures/container2.png");
	Texture texture_specular("resources/textures/container2_specular.png");
	Texture texture_emission("resources/textures/container2_emission.png");

	texture.Bind(0);
	texture_specular.Bind(1);
	texture_emission.Bind(2);

	glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

	m_camera.Position = glm::vec3(4.0f, 2.0f, 4.0f);
	glm::vec3 direction = glm::normalize(-m_camera.Position);

	float yaw = glm::degrees(atan2(direction.z, direction.x));
	float pitch = glm::degrees(asin(direction.y));

	m_camera.SetDirection(yaw, pitch);

	shader.use();
	shader.setVec3("pointLights[0].position", lightPos);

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
		model = glm::translate(model, glm::vec3(15.0f, 0.0f, 15.0f));
		
		glm::mat4 view = m_camera.GetViewMatrix();

		glm::mat4 projection = glm::perspective(glm::radians(m_camera.Fov), WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);

		glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

		shader.setMat4("model", model);
		shader.setMat4("view", view);
		shader.setMat4("projection", projection);
		shader.setMat3("normalMatrix", normalMatrix);

		shader.setVec3("viewPos", m_camera.Position);

		shader.setInt("material.diffuse", 0); // texture unit
		shader.setInt("material.specular", 1);
		
		shader.setFloat("material.shininess", 0.4f * 128.0f);

		glm::vec3 lightColor(1.0f, 0.0f, 0.0f);
		float lightIntensity = 1.0f;

		glm::vec3 ambientColor = lightColor * 0.2f * lightIntensity;
		glm::vec3 diffuseColor = lightColor * lightIntensity;
		glm::vec3 specularColor = lightColor * lightIntensity;	

		shader.setVec3("pointLights[0].ambient", ambientColor);
		shader.setVec3("pointLights[0].diffuse", diffuseColor);
		shader.setVec3("pointLights[0].specular", specularColor);

		shader.setFloat("pointLights[0].constant", 1.0f);
		shader.setFloat("pointLights[0].linear", 0.045f);
		shader.setFloat("pointLights[0].quadratic", 0.00075f);

		shader.setVec3("dirLight.direction", glm::vec3(0.0f, -1.0f, 0.0f));
		shader.setVec3("dirLight.ambient", glm::vec3(0.15f));
		shader.setVec3("dirLight.diffuse", glm::vec3(0.65f));
		shader.setVec3("dirLight.specular", glm::vec3(1.0f));

		shader.setInt("numPointLights", 1);

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glDrawArrays(GL_TRIANGLES, 0, 36);

		lightShader.use();

		model = glm::mat4(1.0f);
		model = glm::translate(model, lightPos);
		model = glm::scale(model, glm::vec3(0.1f));
#
		lightShader.setMat4("model", model);
		lightShader.setMat4("view", view);
		lightShader.setMat4("projection", projection);
		lightShader.setVec3("lightColour", lightColor);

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
