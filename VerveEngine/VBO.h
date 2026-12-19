#ifndef VBO_CLASS_H
#define VBO_CLASS_H
#include <glad/glad.h>
#include<vector>
#include "../Shared/Vertex.h"

class VBO
{
public:
	GLuint ID;
	VBO();

	void Upload(const std::vector<Vertex>& vertices, GLsizeiptr size);


	void Bind();
	void Unbind();
	void Delete();
};

#endif