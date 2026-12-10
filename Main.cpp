#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>

int main()
{
	constexpr int32_t WIDTH = 800;
	constexpr int32_t HEIGHT = 600;
	
	glfwInit();

	auto* _win = glfwCreateWindow(WIDTH, HEIGHT, "Verve Engine", nullptr, nullptr);

	glfwMakeContextCurrent(_win);

	if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD\n";
		glfwTerminate();
		return -1;
	}

	glViewport(0, 0, WIDTH, HEIGHT);

	while (!glfwWindowShouldClose(_win))
	{
		glClearColor(0.3f, 0.5f, 0.2f, 1.0);
		glClear(GL_COLOR_BUFFER_BIT);
		glfwSwapBuffers(_win);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}