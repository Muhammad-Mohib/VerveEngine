#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>

int main()
{
	float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.0f,  0.5f, 0.0f
	};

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

	unsigned int VAO, VBO;

	glGenBuffers(1, &VBO);
	glGenBuffers(1, &VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	while (!glfwWindowShouldClose(_win))
	{
		glClearColor(0.3f, 0.5f, 0.2f, 1.0);
		glClear(GL_COLOR_BUFFER_BIT);

		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(_win);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}