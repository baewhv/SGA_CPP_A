#include "framework.h"

RectUV::RectUV(Vector2 size, Vector2 StartUV, Vector2 EndUV, D3D11_PRIMITIVE_TOPOLOGY type)
	:Shape(0,0), type(type)
{
	Float2 half_size = Float2(size.x / 2.0f, size.y / 2.0f);

	Float2& hf = half_size;
	//half_size 의 별명. 레퍼런스.

	vertices_uv.emplace_back(-hf.x, -hf.y, StartUV.x, StartUV.y);	//좌상
	vertices_uv.emplace_back(+hf.x, -hf.y, StartUV.x, StartUV.y);	//우상
	vertices_uv.emplace_back(-hf.x, +hf.y, StartUV.x, StartUV.y);	//좌하
	vertices_uv.emplace_back(+hf.x, +hf.y, StartUV.x, StartUV.y);	//우하
	vertices_uv.emplace_back(-hf.x, +hf.y, StartUV.x, StartUV.y);	//좌하
	vertices_uv.emplace_back(-hf.x, -hf.y, StartUV.x, StartUV.y);	//우상

	VS = new VertexShader(L"Shader/VertexShader/VertexUV.hlsl");
	PS = new PixelShader(L"Shader/PixelShader/PixelUV.hlsl");

	VB = new VertexBuffer(vertices_uv.data(), sizeof(VertexUV), vertices_uv.size());
	CB = new ColourBuffer();
}

RectUV::~RectUV()
{
}

void RectUV::Render()
{
}
