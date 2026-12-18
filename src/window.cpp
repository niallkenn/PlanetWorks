#include <iostream>
#include "window.hpp"
#include "camera.hpp"

// Called when window is resized
// Must have window param, even if not used, setcallback function requires it
void window_framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void window_mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	Window* instance = (Window*)(glfwGetWindowUserPointer(window));

	if (instance)
	{
		if (instance->first_mouse_move)
		{
			instance->last_mouse_position.x = (float)xpos;
			instance->last_mouse_position.y = (float)ypos;
			instance->first_mouse_move = false;
		}

		instance->mouse_position = glm::vec2(
			(float)xpos,
			(float)ypos
		);

		instance->mouse_moved = true;
	}
}

void window_scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	Window* instance = (Window*)(glfwGetWindowUserPointer(window));

	float minFov = 20.0f;
	float maxFov = 45.0f;

	if (instance)
	{
		instance->scroll_offset += (float)yoffset;
	}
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
	glfwSetWindowUserPointer(m_window_ptr, this);
	glfwSetCursorPosCallback(m_window_ptr, window_mouse_callback);
	glfwSetScrollCallback(m_window_ptr, window_scroll_callback);

	glfwSetInputMode(m_window_ptr, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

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

bool Window::IsKeyPressed(int key) const
{
	return glfwGetKey(m_window_ptr, key) == GLFW_PRESS;
}