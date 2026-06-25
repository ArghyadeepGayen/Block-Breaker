class VertexBuffer
{
private:
	unsigned int mRendererID;
public:
	VertexBuffer(unsigned int size, const void* data);
	void Bind();
};