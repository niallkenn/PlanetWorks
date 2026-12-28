#ifndef APP_HPP
#define APP_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.hpp"
#include "camera.hpp"

class Application
{
private:
	void calculateDeltaTime();

	bool m_running;
	Window m_window;
	Camera m_camera;

	float m_deltaTime;
	float m_lastTime;

public:
	Application();

	~Application() = default;

	void run();
	void processInput(const glm::vec3& planetCenter);
};

#endif // APP_HPP