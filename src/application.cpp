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
#include "planetaryBody.hpp"
#include <building.hpp>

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

	Shader crosshairShader("src/shaders/crosshairVertex.glsl", "src/shaders/crosshairFragment.glsl");
	crosshairShader.build();

	PlanetaryBody earth(glm::vec3(0.0f), 100.0f, 2.0f, Model("resources/models/planets/earth/planet.obj"));
	PlanetaryBody sun(glm::vec3(800.0f, 0.0f, 0.0f), 30.0f, 1.0f, Model("resources/models/planets/sun/sun.obj"));
	Model crosshair("resources/models/crosshair/crosshair.obj");

	Building cube(Model("resources/models/buildings/cube.obj"), 0);

	earth.model.bind(shader);
	sun.model.bind(shader);

	earth.generateTiles();

	m_camera.position = glm::vec3(0.0f , 0.0f, 110.0f);
	m_camera.movementSpeed = 5.0f;

	m_camera.setUpDirection(m_camera.position - earth.position);

	bool gPressed = false;
	bool bPressed = false;
	bool buildCube = false;
	Tile buildTile{};

	while (m_running && !m_window.shouldClose())
	{
		calculateDeltaTime();

		processInput(earth.position);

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

		if (m_window.leftMouseDown && !m_window.leftMousePressed)
		{
			glm::vec3 rayOrigin = m_camera.position;
			glm::vec3 rayDirection = glm::normalize(m_camera.front);

			int hitTile = earth.getSelectedTile(rayOrigin, rayDirection);

			earth.selectTile(hitTile, m_window.isKeyPressed(GLFW_KEY_LEFT_SHIFT));
			buildTile = earth.tiles[hitTile];
		}
		m_window.leftMousePressed = m_window.leftMouseDown;

		bool gDown = m_window.isKeyPressed(GLFW_KEY_G);
		if (gDown && !gPressed)
		{
			earth.gridOn = !earth.gridOn;
		}
		gPressed = gDown;

		bool bDown = m_window.isKeyPressed(GLFW_KEY_B);
		if (bDown && !bPressed)
		{
			for (Tile& tile : earth.tiles)
			{
				if (tile.selected && !tile.occupied)
				{
					cube.occupiedTiles.push_back(tile.id);
					tile.buildingID = cube.id;
					tile.occupied = true;
				}
			}
		}

		bPressed = bDown;

		shader.use();

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		m_camera.setProjectionMatrix(WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 2000.0f);

		m_camera.bind(shader);

		shader.setVec3("dirLight.direction", glm::normalize(earth.position - sun.position));
		shader.setVec3("dirLight.ambient", glm::vec3(0.2f));
		shader.setVec3("dirLight.diffuse", glm::vec3(0.7f));
		shader.setVec3("dirLight.specular", glm::vec3(0.4f));

		earth.draw(shader);

		earth.drawTiles(shader);
		if (earth.gridOn) earth.drawTileGrid(shader);

		sun.model.setTranslation(glm::vec3(800.0f, 0.0f, 0.0f));
		sun.draw(shader);

		for (int i = 0; i < cube.occupiedTiles.size(); i++)
		{
			Tile tile = earth.tiles[cube.occupiedTiles[i]];

			glm::vec3 up = glm::normalize(tile.normal);
			glm::vec3 right = glm::normalize(tile.corners[1] - tile.corners[0]);
			right = glm::normalize(right - up * glm::dot(right, up));
			glm::vec3 forward = glm::normalize(glm::cross(right, up));
			glm::mat3 rotationMatrix(1.0f);
			rotationMatrix[0] = right;
			rotationMatrix[1] = up;
			rotationMatrix[2] = forward;
			glm::quat rotation = glm::quat_cast(rotationMatrix);
			cube.model.setRotation(rotation);

			cube.model.setTranslation(tile.position);

			cube.model.updateMatrices();
			cube.model.bind(shader);

			shader.use();
			cube.draw(shader);
		}



		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		crosshairShader.use();

		float crosshairWidth = 28.0f;

		crosshairShader.setVec2("scale", glm::vec2(crosshairWidth / WINDOW_WIDTH, crosshairWidth / WINDOW_HEIGHT));
		crosshair.draw(crosshairShader);

		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);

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