#include <iostream>
#include "application.hpp"

// Entry point
int main()
{
	Application app;

	if (!app.Init()) return -1;

	app.Run();
	app.Shutdown();

	return 0;
}