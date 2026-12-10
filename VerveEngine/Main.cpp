#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include "Window.h"

int main()
{
	float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.0f,  0.5f, 0.0f
	};

	const char* vertexShader = R"(

	#version 330 core
	layout(location=0) in vec3 aPos;
	out vec4 vertexColor;
	void main()
	{
		gl_Position= vec4(aPos, 1.0);
		vertexColor = vec4(0.5, 0.0,0.0, 1.0);
	}
)";

	const char* fragmentShader = R"(
	#version 330 core
	out vec4 FragColor;
	in vec4 vertexColor;
	void main()
	{	
		FragColor = vertexColor;
	}
	)";

	auto _window = Window();

	unsigned int shaderProgram, VS, FS;


	VS = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(VS, 1, &vertexShader, NULL);
	glCompileShader(VS);


	int  success;
	char infoLog[512];
	glGetShaderiv(VS, GL_COMPILE_STATUS, &success);


	if (!success)
	{
		glGetShaderInfoLog(VS, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
	else
	{
		std::cout << "Vert compiled \n";
	}

	FS = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(FS, 1, &fragmentShader, NULL);
	glCompileShader(FS);

	int  success1;
	char infoLog1[512];
	glGetShaderiv(FS, GL_COMPILE_STATUS, &success1);


	if (!success1)
	{
		glGetShaderInfoLog(FS, 512, NULL, infoLog1);
		std::cout << "ERROR::SHADER::FRAG::COMPILATION_FAILED\n" << infoLog1 << std::endl;
	}
	else
	{
		std::cout << "Frag compiled \n";
	}


	shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, VS);
	glAttachShader(shaderProgram, FS);
	glLinkProgram(shaderProgram);

	unsigned int VAO, VBO;


	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	while (!glfwWindowShouldClose(_window.GetGlfwWindow()))
	{
		glClearColor(0.3f, 0.5f, 0.2f, 1.0);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(_window.GetGlfwWindow());
		glfwPollEvents();
	}
	glDeleteShader(VS);
	glDeleteShader(FS);
	glfwTerminate();
	return 0;
}