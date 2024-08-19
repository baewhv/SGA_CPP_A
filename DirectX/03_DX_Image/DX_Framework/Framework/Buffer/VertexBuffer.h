#pragma once
class VertexBuffer
{
private:
	ID3D11Buffer* buffer;


	UINT stride;


	UINT offset;

public:
	VertexBuffer(void* data, UINT s, UINT count);
	~VertexBuffer();

	void Set(D3D11_PRIMITIVE_TOPOLOGY type);

};
