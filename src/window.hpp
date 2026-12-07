#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

GLFWwindow* window_init(int width, int height, const char* title);

void window_framebuffer_size_callback(GLFWwindow* window, int width, int height);

void window_process_input(GLFWwindow* window);

#endif // WINDOW_HPP