#include "Window.h"
#include "Config.h"

Window::Window()
{
	glfwInit();
	m_Window = glfwCreateWindow(Config::WindowWidth, Config::WindowHeight, Config::WindowTitle, nullptr, nullptr);
	glfwMakeContextCurrent(GetGlfwWindow());
}

GLFWwindow* Window::GetGlfwWindow() const
{
	return m_Window;
}