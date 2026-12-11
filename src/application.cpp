#include "application.hpp"
#include "window.hpp"
#include "shader.hpp"
#include "vertexArray.hpp"
#include "vertexBuffer.hpp"
#include "indexBuffer.hpp"

bool Application::Init()
{
	m_running = true;
	
	if (!m_window.Create(1280, 720, "PlanetWorks")) return false;

	return true;
}

void Application::Run()
{
	float vertices[] = {
		-0.5f, -0.5f,
		0.5f, -0.5f,
		0.0f,  0.5f,
	};

	unsigned int indices[] = {
		0, 1, 2
	};

	VertexArray va;
	VertexBuffer vb(vertices, 3 * 2 * sizeof(float));

	VertexBufferLayout layout;
	layout.Push<float>(2);
	va.AddBuffer(vb, layout);

	IndexBuffer ib(indices, 3);

	Shader shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
	shader.build();
	shader.use();

	while (m_running && !m_window.ShouldClose())
	{
		m_window.ProcessInput();

		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		shader.use();
		va.Bind();
		ib.Bind();

		glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr);

		m_window.Update();
	}
}

void Application::Shutdown()
{
	m_window.Destroy();
	m_running = false;
}