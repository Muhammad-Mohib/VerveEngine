#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include "Window.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "VAO.h"
#include "EBO.h"
#include "Config.h"

int main()
{
	float vertices[] = {
		// Positions (x, y, z)
		-1.000000f, -1.000000f,  1.000000f,
		-1.000000f, -1.000000f,  1.000000f,
		-1.000000f, -1.000000f,  1.000000f,
		-1.000000f,  1.000000f,  1.000000f,
		-1.000000f,  1.000000f,  1.000000f,
		-1.000000f,  1.000000f,  1.000000f,
		-1.000000f, -1.000000f, -1.000000f,
		-1.000000f, -1.000000f, -1.000000f,
		-1.000000f, -1.000000f, -1.000000f,
		-1.000000f,  1.000000f, -1.000000f,
		-1.000000f,  1.000000f, -1.000000f,
		-1.000000f,  1.000000f, -1.000000f,
		 1.000000f, -1.000000f,  1.000000f,
		 1.000000f, -1.000000f,  1.000000f,
		 1.000000f, -1.000000f,  1.000000f,
		 1.000000f,  1.000000f,  1.000000f,
		 1.000000f,  1.000000f,  1.000000f,
		 1.000000f,  1.000000f,  1.000000f,
		 1.000000f, -1.000000f, -1.000000f,
		 1.000000f, -1.000000f, -1.000000f,
		 1.000000f, -1.000000f, -1.000000f,
		 1.000000f,  1.000000f, -1.000000f,
		 1.000000f,  1.000000f, -1.000000f,
		 1.000000f,  1.000000f, -1.000000f,

		 // Normals (x, y, z)
		  0.000000f,  0.000000f,  1.000000f,
		  0.000000f, -1.000000f,  0.000000f,
		 -1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f,  1.000000f,
		  0.000000f,  1.000000f,  0.000000f,
		 -1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f, -1.000000f,
		  0.000000f, -1.000000f,  0.000000f,
		 -1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f, -1.000000f,
		  0.000000f,  1.000000f,  0.000000f,
		 -1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f,  1.000000f,
		  0.000000f, -1.000000f,  0.000000f,
		  1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f,  1.000000f,
		  0.000000f,  1.000000f,  0.000000f,
		  1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f, -1.000000f,
		  0.000000f, -1.000000f,  0.000000f,
		  1.000000f,  0.000000f,  0.000000f,
		  0.000000f,  0.000000f, -1.000000f,
		  0.000000f,  1.000000f,  0.000000f,
		  1.000000f,  0.000000f,  0.000000f,

		  // Texture coordinates (u, v)
		  0.375000f, 0.000000f,
		  0.125000f, 0.250000f,
		  0.375000f, 1.000000f,
		  0.625000f, 0.000000f,
		  0.875000f, 0.250000f,
		  0.625000f, 1.000000f,
		  0.375000f, 0.750000f,
		  0.125000f, 0.500000f,
		  0.375000f, 0.750000f,
		  0.625000f, 0.750000f,
		  0.875000f, 0.500000f,
		  0.625000f, 0.750000f,
		  0.375000f, 0.250000f,
		  0.375000f, 0.250000f,
		  0.375000f, 0.250000f,
		  0.625000f, 0.250000f,
		  0.625000f, 0.250000f,
		  0.625000f, 0.250000f,
		  0.375000f, 0.500000f,
		  0.375000f, 0.500000f,
		  0.375000f, 0.500000f,
		  0.625000f, 0.500000f,
		  0.625000f, 0.500000f,
		  0.625000f, 0.500000f
	};

	unsigned int indices[] = {
		2,  5, 11,
		2, 11,  8,
		6,  9, 21,
		6, 21, 18,
		20, 23, 17,
		20, 17, 14,
		12, 15,  3,
		12,  3,  0,
		7, 19, 13,
		7, 13,  1,
		22, 10,  4,
		22,  4, 16
	};


	const char* vertexShader = R"(

	#version 330 core
	layout(location=0) in vec3 aPos;
	layout(location=1) in vec3 aColor;
	out vec4 vertexColor;
	uniform mat4 model;
	uniform mat4 projection;
	uniform mat4 view;
	void main()
	{
		gl_Position = projection * view * model * vec4(aPos, 1.0);
		vertexColor = vec4(aColor, 1.0);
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

	VAO vao1;
	vao1.Bind();
	VBO vbo1;
	vbo1.Bind();

	EBO ebo1;

	ebo1.Bind();

	vbo1.Upload(vertices, sizeof(vertices));

	ebo1.Upload(indices, sizeof(indices));

	vao1.LinkVBO(vbo1, 0);

	//unsigned int VAO, VBO;

	//

	//glGenBuffers(1, &VBO);
	//glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//glGenVertexArrays(1, &VAO);
	//glBindVertexArray(VAO);

	//glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	//glEnableVertexAttribArray(0);

	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
	//glEnableVertexAttribArray(1);

	glEnable(GL_DEPTH_TEST);

	//int totalFloats = sizeof(vertices) / sizeof(vertices[0]);

	//for (int i = 0; i < totalFloats; i += 6)
	//{
	//	glm::vec4 apos(
	//		vertices[i],
	//		vertices[i + 1],
	//		vertices[i + 2],
	//		1.0f
	//	);

	//	auto x = projection * view * model * apos;

	//	std::cout << "Clip: "
	//		<< x.x << "  "
	//		<< x.y << "  "
	//		<< x.z << "  "
	//		<< x.w << '\n';

	//	std::cout << "NDC: "
	//		<< x.x / x.w << "  "
	//		<< x.y / x.w << "  "
	//		<< x.z / x.w << "\n\n";
	//}

	while (!glfwWindowShouldClose(_window.GetGlfwWindow()))
	{
		glClearColor(0.3f, 0.5f, 0.2f, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(shaderProgram);


		glm::mat4 model = glm::mat4(1.0f);
		model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.0f, 1.0f, 0.0f));

		glm::mat4 view = glm::mat4(1.0f);

		view = glm::translate(view, glm::vec3(0.0f, -0.5f, -5.0f));

		glm::mat4 projection;
		projection = glm::perspective(glm::radians(45.0f), (float)Config::WindowWidth / (float)Config::WindowHeight, 0.1f, 100.0f);

		int modelLoc = glGetUniformLocation(shaderProgram, "model");
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

		int viewLoc = glGetUniformLocation(shaderProgram, "view");
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

		int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

		vao1.Bind();
		//glDrawArrays(GL_TRIANGLES, 0,
		//	sizeof(vertices) / (6 * sizeof(float)));
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(_window.GetGlfwWindow());
		glfwPollEvents();
	}

	glDeleteShader(VS);
	glDeleteShader(FS);
	glfwTerminate();
	return 0;
}








//
//flowchart TD
//A["FBX / GLB / OBJ"] -- > B["Asset Importer"]
//B-- > C["Intermediate Scene Representation"]
//C-- > D["Mesh Processing"]
//C-- > E["Skeleton Processing"]
//C-- > F["Animation Processing"]
//C-- > G["Material Processing"]
//D-- > H["Quantization and Compression"]
//E-- > H
//F-- > H
//G-- > I["Texture Processing"]
//H-- > J["Asset Compiler"]
//I-- > J
//J-- > K["Asset Database"]
//K-- > L["Runtime Asset Manager"]
//L-- > M["CPU Memory"]
//M-- > N["GPU Resource Upload"]
