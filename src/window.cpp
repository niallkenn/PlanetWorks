#include <iostream>
#include "window.hpp"
#include "camera.hpp"

// Called when window is resized
// Must have window param, even if not used, setcallback function requires it
void window_framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void window_mouse_pos_callback(GLFWwindow* window, double xpos, double ypos)
{
	Window* instance = (Window*)(glfwGetWindowUserPointer(window));

	if (instance)
	{
		if (instance->firstMouseMove)
		{
			instance->lastMousePosition.x = (float)xpos;
			instance->lastMousePosition.y = (float)ypos;
			instance->firstMouseMove = false;
		}

		instance->mousePosition = glm::vec2(
			(float)xpos,
			(float)ypos
		);

		instance->mouseMoved = true;
	}
}

void window_scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	Window* instance = (Window*)(glfwGetWindowUserPointer(window));

	float minFov = 20.0f;
	float maxFov = 45.0f;

	if (instance)
	{
		instance->scrollOffset += (float)yoffset;
	}
}

void window_mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	Window* instance = (Window*)(glfwGetWindowUserPointer(window));

	if (instance)
	{
		if (button == GLFW_MOUSE_BUTTON_LEFT)
		{
			if (action == GLFW_PRESS)
			{
				instance->leftMouseDown = true;
			}
			else if (action == GLFW_RELEASE)
			{
				instance->leftMouseDown = false;
			}
		}
	}
}

Window::Window(int width, int height, const char* title)
	: m_windowPtr(nullptr), m_firstMove(true), mousePosition(glm::vec2(0.0f)), lastMousePosition(glm::vec2(0.0f)), mouseMoved(false),
	firstMouseMove(true), scrollOffset(0.0f), leftMouseDown(false), leftMousePressed(false)
{
	this->create(width, height, title);
}

Window::~Window()
{
	m_windowPtr = nullptr;
}

Window::Window(Window&& other) noexcept
	: m_windowPtr(other.m_windowPtr), m_firstMove(std::move(other.m_firstMove)), mousePosition(std::move(other.mousePosition)),
	lastMousePosition(std::move(other.lastMousePosition)), mouseMoved(std::move(other.mouseMoved)),
	firstMouseMove(std::move(other.firstMouseMove)), scrollOffset(std::move(other.scrollOffset)), leftMouseDown(std::move(other.leftMouseDown)),
	leftMousePressed(std::move(other.leftMousePressed))
{

}

Window& Window::operator=(Window&& other) noexcept
{
	if (this != &other)
	{	
		m_windowPtr = other.m_windowPtr;
		m_firstMove = other.m_firstMove;
		mousePosition = other.mousePosition;
		lastMousePosition = other.lastMousePosition;
		mouseMoved = other.mouseMoved;
		firstMouseMove = other.firstMouseMove;
		scrollOffset = other.scrollOffset;
		leftMouseDown = other.leftMouseDown;
		leftMousePressed = other.leftMousePressed;

		other.m_windowPtr = nullptr;
	}

	return *this;
}

bool Window::create(int width, int height, const char* title)
{
	if (!glfwInit())
	{
		std::cerr << "ERROR::GLFW::FAILED_TO_INIT" << std::endl;
		return false;
	}

	m_windowPtr = glfwCreateWindow(width, height, title, NULL, NULL);

	if (!m_windowPtr)
	{
		std::cerr << "ERROR::WINDOW::FAILED_TO_CREATE" << std::endl;
		destroy();
		return false;
	}

	// Creates an opengl context attached to the window
	glfwMakeContextCurrent(m_windowPtr);

	// Init glad first
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		destroy();
		std::cerr << "ERROR::GLAD::FAILED_TO_INIT" << std::endl;
		return false;
	}

	glViewport(0, 0, width, height);

	// Tell glfw what function is called when window is resized
	glfwSetFramebufferSizeCallback(m_windowPtr, window_framebuffer_size_callback);
	glfwSetWindowUserPointer(m_windowPtr, this);
	glfwSetCursorPosCallback(m_windowPtr, window_mouse_pos_callback);
	glfwSetScrollCallback(m_windowPtr, window_scroll_callback);
	glfwSetMouseButtonCallback(m_windowPtr, window_mouse_button_callback);

	glfwSetInputMode(m_windowPtr, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	return true;
}

void Window::update()
{
	// Processes pending events, like window resize, calls callback functions etc
	glfwPollEvents();

	// Swaps the front and back buffers of the window
	glfwSwapBuffers(m_windowPtr);
}

void Window::destroy()
{
	if (m_windowPtr)
	{
		glfwDestroyWindow(m_windowPtr);
		m_windowPtr = nullptr;
	}

	glfwTerminate();
}

bool Window::shouldClose() const
{
	return glfwWindowShouldClose(m_windowPtr);
}

bool Window::isKeyPressed(int key) const
{
	return glfwGetKey(m_windowPtr, key) == GLFW_PRESS;
}