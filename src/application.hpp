#ifndef APP_HPP
#define APP_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.hpp"

class Application
{
private:
	bool m_running = false;
	Window m_window {};

public:
	bool Init();
	void Run();
	void Shutdown();
};

#endif // APP_HPP