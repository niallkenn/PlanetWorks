#include <iostream>
#include "window.hpp"

// Called when window is resized
// Must have window param, even if not used, setcallback function requires it
void window_framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

bool Window::Create(int width, int height, const char* title)
{
	if (!glfwInit())
	{
		std::cerr << "ERROR::GLFW::FAILED_TO_INIT" << std::endl;
		return false;
	}

	m_window_ptr = glfwCreateWindow(width, height, title, NULL, NULL);

	if (!m_window_ptr)
	{
		std::cerr << "ERROR::WINDOW::FAILED_TO_CREATE" << std::endl;
		Destroy();
		return false;
	}

	// Creates an opengl context attached to the window
	glfwMakeContextCurrent(m_window_ptr);

	// Init glad first
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		Destroy();
		std::cerr << "ERROR::GLAD::FAILED_TO_INIT" << std::endl;
		return false;
	}

	glViewport(0, 0, width, height);

	// Tell glfw what function is called when window is resized
	glfwSetFramebufferSizeCallback(m_window_ptr, window_framebuffer_size_callback);

	return true;
}

void Window::Update()
{
	// Processes pending events, like window resize, calls callback functions etc
	glfwPollEvents();

	// Swaps the front and back buffers of the window
	glfwSwapBuffers(m_window_ptr);
}

void Window::Destroy()
{
	if (m_window_ptr)
	{
		glfwDestroyWindow(m_window_ptr);
		m_window_ptr = nullptr;
	}

	glfwTerminate();
}

bool Window::ShouldClose() const
{
	return glfwWindowShouldClose(m_window_ptr);
}

void Window::ProcessInput()
{
	if (glfwGetKey(m_window_ptr, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(m_window_ptr, true);
}