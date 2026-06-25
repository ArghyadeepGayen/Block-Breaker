#include "VertexBuffer.h"
#include "glad/glad.h"

VertexBuffer::VertexBuffer(unsigned int size, const void* data)
{
	glGenBuffers(1, &mRendererID);
	glBindBuffer(GL_ARRAY_BUFFER, mRendererID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void VertexBuffer::Bind()
{
	glBindBuffer(GL_ARRAY_BUFFER, mRendererID);
}
