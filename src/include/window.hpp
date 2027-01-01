#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Window
{
private:
	GLFWwindow* m_windowPtr;
	bool m_firstMove;

	bool create(int width, int height, const char* title);
	void destroy();
public:
	Window(int width, int height, const char* title);

	~Window();

	Window(const Window& other) = delete;
	Window& operator=(const Window& other) = delete;

	Window(Window&& other) noexcept;
	Window& operator=(Window&& other) noexcept;

	glm::vec2 mousePosition;
	glm::vec2 lastMousePosition;
	bool mouseMoved;
	bool firstMouseMove;
	float scrollOffset;
	bool leftMouseDown;
	bool leftMousePressed;

	void update();
	bool shouldClose() const;
	bool isKeyPressed(int key) const;
};

#endif // WINDOW_HPP