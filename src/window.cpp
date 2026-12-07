#include <iostream>
#include "window.hpp"

// Create an initialise glfw window
GLFWwindow* window_init(int width, int height, const char* title)
{
	if (!glfwInit())
	{
		std::cerr << "ERROR::GLFW::FAILED_TO_INIT" << std::endl;
		return NULL;
	}

	GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
	if (!window)
	{
		std::cerr << "ERROR::WINDOW::FAILED_TO_CREATE" << std::endl;
		return NULL;
	}

	// Creates an opengl context attached to the window
	glfwMakeContextCurrent(window);

	// Init glad first
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "ERROR::GLAD::FAILED_TO_INIT" << std::endl;
		return NULL;
	}

	glViewport(0, 0, width, height);

	// Tell glfw what function is called when window is resized
	glfwSetFramebufferSizeCallback(window, window_framebuffer_size_callback);

	return window;
}

// Called when window is resized
// Must have window param, even if not used, setcallback function requires it
void window_framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

// Process inputs like key presses
void window_process_input(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}