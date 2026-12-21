#include "VAO.h"
#include "../Shared/SkinnedVertex.h"

VAO::VAO()
{
	glGenVertexArrays(1, &ID);
}

void VAO::LinkVBO(VBO& VBO, GLuint layout, GLsizei stride = sizeof(Vertex))
{
	//VBO.Bind();
	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	//glEnableVertexAttribArray(layout);
	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	//glEnableVertexAttribArray(layout+1);
	//VBO.Unbind();

	VBO.Bind();

	glVertexAttribPointer(
		layout,
		3,
		GL_FLOAT,
		GL_FALSE,
		stride,
		(void*)0
	);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)12);
	glEnableVertexAttribArray(1);


	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)24);
	glEnableVertexAttribArray(2);

	glEnableVertexAttribArray(layout);

	VBO.Unbind();
}


void VAO::Bind()
{
	glBindVertexArray(ID);
}

void VAO::Unbind()
{
	glBindVertexArray(0);
}

void VAO::Delete()
{
	glDeleteVertexArrays(1, &ID);
}

void VAO::LinkSkinned(VBO& vbo)
{
	LinkVBO(vbo, 0, sizeof(SkinnedVertex));

	vbo.Bind();
	glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE, sizeof(SkinnedVertex), (void*)offsetof(SkinnedVertex, Joints));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*)offsetof(SkinnedVertex, Weights));
	glEnableVertexAttribArray(4);

	vbo.Unbind();
}