#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include "Window.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include<vector>

#include "VAO.h"
#include "EBO.h"
#include "Config.h"
#include "AssetReader.h"
#include "Pose.h"
#include "Rig.h"

int main()
{
	AssetReader assetReader;

	const char* vertexShader = R"(

	#version 330 core
	layout(location=0) in vec3 aPos;
	layout(location=1) in vec3 aNormal;
	layout(location=2) in vec2 aUVs;
	layout(location=3) in uvec4 aJoints;
	layout(location=4) in vec4 aWeights;
	uniform mat4 model;
	uniform mat4 projection;
	uniform mat4 view;
	
	const int MAX_BONES = 64;
	uniform mat4 uBones[MAX_BONES];
	uniform bool uSkinned;

	out vec3 Normal; 
	void main()
	{
		mat4 skin = mat4(1.0);
		if(uSkinned)
		{
			skin = aWeights.x * uBones[aJoints.x]
		     + aWeights.y * uBones[aJoints.y]
		     + aWeights.z * uBones[aJoints.z]
		     + aWeights.w * uBones[aJoints.w];
		}
		gl_Position = projection * view * model * skin * vec4(aPos, 1.0);
		Normal = mat3(model) * mat3(skin) * aNormal;
	}
)";

	const char* fragmentShader = R"(
	#version 330 core
	in vec3 Normal;
	out vec4 FragColor;
	void main()
	{	
		vec3 lightDir = normalize(vec3(0.4,0.6,0.7));
		float light = max(dot(normalize(Normal), lightDir), 0.0);
		vec3 color = vec3(1.0,0.3,0.4);
		FragColor = vec4(color * (0.2 + 0.8* light),1.0);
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

	auto assetImportedOne = assetReader.ReadMeshBin("C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline\\VERVE_TEST2.meshbin");
	auto skeleton = assetReader.ReadSkelBin("C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline\\VERVE_TEST2.skelbin");
	auto rigData = assetReader.ReadRigBin("C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline\\VERVE_TEST2.rigbin");
	Rig rig;

	if (!rig.Load(rigData, skeleton.header, skeleton.joints))
		std::cerr << "Rig doesn't match the skeleton\n";
	
	// With no rig file yet, the reference pose must equal the bind pose
	std::vector<JointPose> bindPose = Pose::BindPose(skeleton);
	std::vector<JointPose> ref = rig.ReferencePose();
	float maxDiff = 0.0f;
	for (size_t j = 0; j < bindPose.size(); ++j)
	{
		maxDiff = std::max(maxDiff, glm::length(bindPose[j].Translation - ref[j].Translation));
		maxDiff = std::max(maxDiff, 1.0f - std::abs(glm::dot(bindPose[j].Rotation, ref[j].Rotation)));
	}
	std::cout << "Reference vs bind: " << maxDiff << "\n";

	const bool skinned = !skeleton.joints.empty() && skeleton.joints.size() <= 64;
	if (!skeleton.joints.empty() && !skinned)
		std::cerr << "Too many bones for the shader\n";

	//std::vector<JointPose> bindPose = Pose::BindPose(skeleton);


	shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, VS);
	glAttachShader(shaderProgram, FS);

	glLinkProgram(shaderProgram);
	VAO vao1;
	vao1.Bind();
	VBO vbo1;

	EBO ebo1;

	vbo1.Bind();

	if (!assetImportedOne.meshData.SkinnedVertices.empty())
	{
		vbo1.Upload(assetImportedOne.meshData.SkinnedVertices, assetImportedOne.meshData.SkinnedVertices.size() * sizeof(SkinnedVertex));
		vao1.LinkSkinned(vbo1);
	}
	else
	{
		vbo1.Upload(assetImportedOne.meshData.Vertices, assetImportedOne.meshData.Vertices.size() * sizeof(Vertex));
		vao1.LinkVBO(vbo1,0, sizeof(Vertex));
	}

	ebo1.Bind();

	ebo1.Upload(assetImportedOne.meshData.Indices, assetImportedOne.meshData.Indices.size() * sizeof(assetImportedOne.meshData.Indices[0]));


	glEnable(GL_DEPTH_TEST);

	for (int i = 0; i < std::min(10, (int)assetImportedOne.meshData.Indices.size()); i++)
	{
		std::cout << assetImportedOne.meshData.Indices[i] << std::endl;
	}

	for (auto index : assetImportedOne.meshData.Indices)
	{
		if (assetImportedOne.meshData.SkinnedVertices.empty())
		{
			if (index >= assetImportedOne.meshData.Vertices.size())
			{
				std::cout << "INVALID INDEX: " << index << std::endl;
			}
		}
		else
		{
			if (index >= assetImportedOne.meshData.SkinnedVertices.size())
			{
				std::cout << "INVALID INDEX: " << index << std::endl;
			}
		}
	}

	const int armL = rig.FindControl("LeftArm.Raise");
	const int armR = rig.FindControl("RightArm.Raise");
	const int headTurn = rig.FindControl("Head.Turn");
	const int headNod = rig.FindControl("Head.Nod");
	const int hipsUp = rig.FindControl("Hips.Up");
	std::cout << "Controls: " << armL << " " << armR << " " << headTurn << " " << headNod << " " << hipsUp << "\n";
	while (!glfwWindowShouldClose(_window.GetGlfwWindow()))
	{
		glClearColor(0.3f, 0.5f, 0.2f, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(shaderProgram);

		glm::mat4 model = glm::mat4(1.0f);
		//model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.0f, 1.0f, 0.0f));

		glm::mat4 view = glm::mat4(1.0f);

		view = glm::translate(view, glm::vec3(0.0f, -0.5f, -3.0f));

		glm::mat4 projection;
		projection = glm::perspective(glm::radians(45.0f), (float)Config::WindowWidth / (float)Config::WindowHeight, 0.1f, 100.0f);

		int modelLoc = glGetUniformLocation(shaderProgram, "model");
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

		int viewLoc = glGetUniformLocation(shaderProgram, "view");
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

		int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

		if (skinned)
		{
			std::vector<JointPose> pose = rig.ReferencePose();
			const float t = (float)glfwGetTime();
			rig.ApplyControl(pose, armL, 60.0f);
			rig.ApplyControl(pose, armR, 60.0f);
			rig.ApplyControl(pose, headTurn, std::sin(t) * 40.0f);
			rig.ApplyControl(pose, headNod, 15.0f);
			rig.ApplyControl(pose, hipsUp, -0.05f - 0.05f * std::sin(t * 2.0f));

			std::vector<glm::mat4> skin = Pose::ComputeSkinMatrices(skeleton, pose);

			glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uBones"), (GLsizei)skin.size(), GL_FALSE, glm::value_ptr(skin[0]));
		}
		glUniform1i(glGetUniformLocation(shaderProgram, "uSkinned"), skinned ? 1 : 0);

		vao1.Bind();
		//glDrawArrays(GL_TRIANGLES, 0,
		//	sizeof(vertices) / (6 * sizeof(float)));
		//glDrawElements(GL_TRIANGLES, (GLsizei)assetImportedOne.meshData.Indices.size(), GL_UNSIGNED_SHORT, nullptr);

		for (const SubMesh& part : assetImportedOne.meshData.SubMeshes)
		{
			glDrawElementsBaseVertex(GL_TRIANGLES, part.IndexCount, GL_UNSIGNED_SHORT, (void*)(part.FirstIndex * sizeof(uint16_t)), part.BaseVertex);
		}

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
