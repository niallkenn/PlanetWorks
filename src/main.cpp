#include <iostream>
#include "window.hpp"

// Entry point
int main()
{
	GLFWwindow* window = window_init(1280, 720, "PlanetWorks");

	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	// Main loop
	while (!glfwWindowShouldClose(window))
	{
		// Process inputs
		window_process_input(window);

		glClearColor(0.1f, 0.4f, 0.9f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		// Processes pending events, like window resize, calls callback functions etc
		glfwPollEvents();
		// Swaps the front and back buffers of the window
		glfwSwapBuffers(window);
	}

	return 0;
}