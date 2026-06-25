#pragma once
class ElementBuffer
{
private:
	unsigned int mRendererID;
public:
	ElementBuffer(unsigned int count, const unsigned int* indices);
	~ElementBuffer();

	void Bind();
};

