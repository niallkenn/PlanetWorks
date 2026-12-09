#include "application.hpp"
#include "window.hpp"
#include "shader.hpp"

bool Application::Init()
{
	m_running = true;
	
	if (!m_window.Create(1280, 720, "PlanetWorks")) return false;

	return true;
}

void Application::Run()
{
	Shader shader("src/vertex.glsl", "src/fragment.glsl");
	shader.build();

	while (m_running && !m_window.ShouldClose())
	{
		m_window.ProcessInput();

		glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		m_window.Update();
	}
}

void Application::Shutdown()
{
	m_window.Destroy();
	m_running = false;
}