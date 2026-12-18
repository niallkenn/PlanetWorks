#ifndef APP_HPP
#define APP_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.hpp"
#include "camera.hpp"

class Application
{
private:
	void CalculateDeltaTime();

	bool m_running = false;
	Window m_window {};
	Camera m_camera {};

	float m_deltaTime;
	float m_lastTime;

public:
	bool Init();
	void Run();
	void Shutdown();
	void ProcessInput();

};

#endif // APP_HPP