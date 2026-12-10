#pragma once

#include<GLFW/glfw3.h>
#include<string>

class Window 
{
public:
	Window();
	GLFWwindow* GetGlfwWindow() const;
private:
	GLFWwindow* m_Window = nullptr;
	void CreateWindow();
};