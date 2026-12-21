#include "VBO.h"
#include "../Shared/SkinnedVertex.h"

VBO::VBO()
{
	glGenBuffers(1, &ID);
}
template void VBO::Upload(const std::vector<Vertex>& vertices, GLsizeiptr size);
template void VBO::Upload(const std::vector<SkinnedVertex>& vertices, GLsizeiptr size);

template<typename T>
void VBO::Upload(const std::vector<T>& vertices, GLsizeiptr size)
{
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, size, vertices.data(), GL_STATIC_DRAW);
}

void VBO::Bind()
{
	glBindBuffer(GL_ARRAY_BUFFER, ID);
}

void VBO::Unbind()
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::Delete()
{
	glDeleteBuffers(1, &ID);
}