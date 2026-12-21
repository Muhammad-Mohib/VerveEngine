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
	template <typename T>
	void Upload(const std::vector<T>& vertices, GLsizeiptr size);


	void Bind();
	void Unbind();
	void Delete();
};

#endif