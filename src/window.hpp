#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Window
{
private:
	GLFWwindow* m_window_ptr;
	bool m_first_move = true;

public:
	glm::vec2 mouse_position{ 0.0f };
	glm::vec2 last_mouse_position{ 0.0f };
	bool mouse_moved = false;
	bool first_mouse_move = true;
	float scroll_offset = 0.0f;	

	bool Create(int width, int height, const char* title);
	void Update();
	bool ShouldClose() const;
	void Destroy();
	bool IsKeyPressed(int key) const;
};

#endif // WINDOW_HPP