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
	float vertices[] = { -1.35073, -1, 1.35073,
-1.35073, -1, 1.35073,
-1.35073, -1, 1.35073,
-1.10264, 1, 1.10264,
-1.10264, 1, 1.10264,
-1.10264, 1, 1.10264,
-1.35073, -1, -1.35073,
-1.35073, -1, -1.35073,
-1.35073, -1, -1.35073,
-1.10264, 1, -1.10264,
-1.10264, 1, -1.10264,
-1.10264, 1, -1.10264,
1.35073, -1, 1.35073,
1.35073, -1, 1.35073,
1.35073, -1, 1.35073,
1.10264, 1, 1.10264,
1.10264, 1, 1.10264,
1.10264, 1, 1.10264,
1.35073, -1, -1.35073,
1.35073, -1, -1.35073,
1.35073, -1, -1.35073,
1.10264, 1, -1.10264,
1.10264, 1, -1.10264,
1.10264, 1, -1.10264,
-1.1599, 0, 1.1599,
-1.1599, 0, 1.1599,
-1.1599, 0, 1.1599,
-1.1599, 0, 1.1599,
-1.17209, 0.152424, -1.17209,
-1.17209, 0.152424, -1.17209,
-1.17209, 0.152424, -1.17209,
-1.17209, 0.152424, -1.17209,
-1.17209, 0.152424, -1.17209,
-1.17209, 0.152424, -1.17209,
1.17209, 0.152424, -1.17209,
1.17209, 0.152424, -1.17209,
1.17209, 0.152424, -1.17209,
1.17209, 0.152424, -1.17209,
1.17209, 0.152424, 1.17209,
1.17209, 0.152424, 1.17209,
1.17209, 0.152424, 1.17209,
1.17209, 0.152424, 1.17209,
1.17209, 0.152424, 1.17209,
1.17209, 0.152424, 1.17209,
-1.31981, 1, 1.31981,
-1.31981, 1, 1.31981,
-1.31981, 1, 1.31981,
-1.30762, 0.847576, -1.30762,
-1.30762, 0.847576, -1.30762,
-1.30762, 0.847576, -1.30762,
-1.30762, 0.847576, -1.30762,
-1.30762, 0.847576, -1.30762,
-1.30762, 0.847576, -1.30762,
1.30762, 0.847576, -1.30762,
1.30762, 0.847576, -1.30762,
1.30762, 0.847576, -1.30762,
1.30762, 0.847576, -1.30762,
1.30762, 0.847576, 1.30762,
1.30762, 0.847576, 1.30762,
1.30762, 0.847576, 1.30762,
1.30762, 0.847576, 1.30762,
1.30762, 0.847576, 1.30762,
1.30762, 0.847576, 1.30762,
-1.10264, 0.768805, 1.10264,
-1.10264, 0.768805, 1.10264,
-1.10264, 0.768805, 1.10264,
-1.10264, 0.768805, -1.10264,
-1.10264, 0.768805, -1.10264,
-1.10264, 0.768805, -1.10264,
1.10264, 0.768805, -1.10264,
1.10264, 0.768805, -1.10264,
1.10264, 0.768805, -1.10264,
1.10264, 0.768805, 1.10264,
1.10264, 0.768805, 1.10264,
1.10264, 0.768805, 1.10264,
-1.30762, 0.847576, 1.30762,
-1.30762, 0.847576, 1.30762,
-1.30762, 0.847576, 1.30762,
-1.30762, 0.847576, 1.30762,
-1.31981, 1, -1.31981,
-1.31981, 1, -1.31981,
-1.31981, 1, -1.31981,
1.31981, 1, -1.31981,
1.31981, 1, -1.31981,
1.31981, 1, -1.31981,
1.31981, 1, 1.31981,
1.31981, 1, 1.31981,
1.31981, 1, 1.31981,
1.1599, 0, 1.1599,
1.1599, 0, 1.1599,
1.1599, 0, 1.1599,
1.1599, 0, 1.1599,
-1.17209, 0.152424, 1.17209,
-1.17209, 0.152424, 1.17209,
-1.17209, 0.152424, 1.17209,
-1.17209, 0.152424, 1.17209,
1.1599, 0, -1.1599,
1.1599, 0, -1.1599,
1.1599, 0, -1.1599,
1.1599, 0, -1.1599,
-1.1599, 0, -1.1599,
-1.1599, 0, -1.1599,
-1.1599, 0, -1.1599,
-1.1599, 0, -1.1599,
-1.07849, 0.188923, 1.07849,
-1.07849, 0.188923, 1.07849,
-1.07849, 0.188923, 1.07849,
-1.07849, 0.188923, 1.07849,
-1.21402, 0.884075, 1.21402,
-1.21402, 0.884075, 1.21402,
-1.21402, 0.884075, 1.21402,
-1.21402, 0.884075, 1.21402,
-1.21402, 0.884075, -1.40123,
-1.21402, 0.884075, -1.40123,
-1.21402, 0.884075, -1.40123,
-1.07849, 0.188923, -1.26569,
-1.07849, 0.188923, -1.26569,
-1.07849, 0.188923, -1.26569,
1.40123, 0.884075, 1.21402,
1.40123, 0.884075, 1.21402,
1.40123, 0.884075, 1.21402,
1.26569, 0.188923, 1.07849,
1.26569, 0.188923, 1.07849,
1.26569, 0.188923, 1.07849,
-1.34058, 0.860426, -1.27467,
-1.34058, 0.860426, -1.27467,
-1.34058, 0.860426, -1.27467,
-1.20505, 0.165275, -1.13914,
-1.20505, 0.165275, -1.13914,
-1.20505, 0.165275, -1.13914,
1.27467, 0.860426, -1.27467,
1.27467, 0.860426, -1.27467,
1.27467, 0.860426, -1.27467,
1.27467, 0.860426, -1.27467,
1.13914, 0.165275, -1.13914,
1.13914, 0.165275, -1.13914,
1.13914, 0.165275, -1.13914,
1.13914, 0.165275, -1.13914,
1.27467, 0.860426, 1.34058,
1.27467, 0.860426, 1.34058,
1.27467, 0.860426, 1.34058,
1.13914, 0.165275, 1.20505,
1.13914, 0.165275, 1.20505,
1.13914, 0.165275, 1.20505,
	};
    unsigned int indices[] = { 77,
49,
112,
77,
112,
110,
56,
60,
139,
56,
139,
133,
34,
28,
127,
34,
127,
134,
92,
38,
121,
92,
121,
104,
7,
19,
13,
7,
13,
1,
3,
15,
72,
3,
72,
63,
12,
88,
24,
12,
24,
0,
20,
98,
90,
20,
90,
14,
6,
100,
96,
6,
96,
18,
2,
26,
102,
2,
102,
8,
4,
10,
79,
4,
79,
44,
10,
22,
82,
10,
82,
79,
22,
16,
85,
22,
85,
82,
16,
4,
44,
16,
44,
85,
70,
67,
64,
70,
64,
73,
21,
9,
66,
21,
66,
69,
17,
23,
71,
17,
71,
74,
11,
5,
65,
11,
65,
68,
52,
78,
46,
52,
46,
81,
53,
47,
80,
53,
80,
83,
59,
55,
84,
59,
84,
87,
75,
57,
86,
75,
86,
45,
39,
93,
25,
39,
25,
89,
37,
41,
91,
37,
91,
99,
29,
35,
97,
29,
97,
101,
95,
33,
103,
95,
103,
27,
107,
111,
114,
107,
114,
117,
122,
118,
108,
122,
108,
105,
32,
94,
106,
32,
106,
116,
58,
76,
109,
58,
109,
119,
43,
62,
120,
43,
120,
123,
50,
30,
115,
50,
115,
113,
128,
124,
130,
128,
130,
135,
137,
132,
138,
137,
138,
142,
40,
36,
136,
40,
136,
141,
61,
42,
143,
61,
143,
140,
48,
54,
131,
48,
131,
125,
31,
51,
126,
31,
126,
129,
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

		view = glm::translate(view, glm::vec3(0.0f, -1.5f, -10.0f));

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
