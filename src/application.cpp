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
#include "mesh.hpp"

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

	glEnable(GL_DEPTH_TEST);

	return true;
}

void Application::Run()
{
	std::vector<float> vertices = {
		// Back face (-Z)
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,

		// Front face (+Z)
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,

		// Left face (-X)
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,

		// Right face (+X)
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,

		 // Bottom face (-Y)
		 -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
		  0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
		  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
		 -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,

		 // Top face (+Y)
		 -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
		  0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
		  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
		 -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f
	};

	std::vector<unsigned int> indices = {
		// Back
		0, 1, 2,  2, 3, 0,
		// Front
		4, 5, 6,  6, 7, 4,
		// Left
		8, 9, 10, 10, 11, 8,
		// Right
		12, 13, 14, 14, 15, 12,
		// Bottom
		16, 17, 18, 18, 19, 16,
		// Top
		20, 21, 22, 22, 23, 20
	};

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();

	Shader lightShader("src/vertexShader.glsl", "src/lightFragmentShader.glsl");
	lightShader.build();

	Texture texture("resources/textures/container2.png", "texture_diffuse");
	Texture texture_specular("resources/textures/container2_specular.png", "texture_specular");

	std::vector<Texture> textures;
	textures.push_back(texture);
	textures.push_back(texture_specular);

	std::vector<Vertex> verticesv;

	for (int i = 0; i < vertices.size() - 7; i += 8)
	{
		Vertex v;
		v.Position = { vertices[i + 0], vertices[i + 1], vertices[i + 2] };
		v.Normal = { vertices[i + 3], vertices[i + 4], vertices[i + 5] };
		v.TexCoords = { vertices[i + 6], vertices[i + 7] };
		verticesv.push_back(v);
	}

	Mesh cube(verticesv, indices, textures);

	glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

	m_camera.Position = glm::vec3(13.0f, 2.0f, 4.0f);
	glm::vec3 direction = glm::normalize(lightPos-m_camera.Position);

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

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, -1.0f, 3.0f));
		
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

		glm::vec3 lightColor(0.1f, 0.9f, 0.4f);
		float lightIntensity = 0.8f;

		glm::vec3 ambientColor = lightColor * 0.1f * lightIntensity;
		glm::vec3 diffuseColor = lightColor * lightIntensity;
		glm::vec3 specularColor = lightColor * lightIntensity;	

		shader.setVec3("pointLights[0].ambient", ambientColor);
		shader.setVec3("pointLights[0].diffuse", diffuseColor);
		shader.setVec3("pointLights[0].specular", specularColor);

		shader.setFloat("pointLights[0].constant", 1.0f);
		shader.setFloat("pointLights[0].linear", 0.045f);
		shader.setFloat("pointLights[0].quadratic", 0.00075f);

		shader.setVec3("dirLight.direction", glm::vec3(0.0f, -1.0f, 0.0f));
		shader.setVec3("dirLight.ambient", glm::vec3(0.2f));
		shader.setVec3("dirLight.diffuse", glm::vec3(0.7f));
		shader.setVec3("dirLight.specular", glm::vec3(1.0f));

		shader.setInt("numPointLights", 1);

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		cube.Draw(shader);

		lightShader.use();

		model = glm::mat4(1.0f);
		model = glm::translate(model, lightPos);
		model = glm::scale(model, glm::vec3(0.1f));

		lightShader.setMat4("model", model);
		lightShader.setMat4("view", view);
		lightShader.setMat4("projection", projection);
		lightShader.setVec3("lightColour", lightColor);

		cube.Draw(lightShader);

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
