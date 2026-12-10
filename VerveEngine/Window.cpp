#include<glad/glad.h>
#include "Window.h"
#include "Config.h"
#include<iostream>

Window::Window()
{
	glfwInit();
	m_Window = glfwCreateWindow(Config::WindowWidth, Config::WindowHeight, Config::WindowTitle, nullptr, nullptr);
	glfwMakeContextCurrent(GetGlfwWindow());

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD\n";
		glfwTerminate();
	}

	glViewport(0, 0, Config::WindowWidth, Config::WindowHeight);

}

GLFWwindow* Window::GetGlfwWindow() const
{
	return m_Window;
}