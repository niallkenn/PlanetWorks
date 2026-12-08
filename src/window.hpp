#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Window
{
private:
	GLFWwindow* m_window_ptr;

	void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

public:
	bool Create(int width, int height, const char* title);
	void Update();
	bool ShouldClose() const;
	void Destroy();
	void ProcessInput();
};

#endif // WINDOW_HPP