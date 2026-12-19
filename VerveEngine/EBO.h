#ifndef EBO_CLASS_H
#define EBO_CLASS_H
#include <glad/glad.h>
#include<vector>
class EBO
{
public:
	GLuint ID;
	EBO();

	void Upload(const std::vector<uint16_t>& indices, GLsizeiptr size);
	void Bind();
	void Unbind();
	void Delete();
};

#endif