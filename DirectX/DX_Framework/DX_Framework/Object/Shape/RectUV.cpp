#include "framework.h"

RectUV::RectUV(Vector2 size, Vector2 StartUV, Vector2 EndUV, D3D11_PRIMITIVE_TOPOLOGY type)
	: Shape(0, 0), type(type)
{
	Float2 half_size = Float2(size.x / 2.0f, size.y / 2.0f);

	Float2& hf = half_size;
	// half_size의 별명으로 hf를 만들어준 것
	// 자세한 건 C++ 11의 레퍼런스 기능에 대해 알아볼 것

	vertices_uv.emplace_back(-hf.x, -hf.y, StartUV.x,	StartUV.y); // 왼쪽 위
	vertices_uv.emplace_back(+hf.x, -hf.y, EndUV.x,		StartUV.y); // 오른쪽 위
	vertices_uv.emplace_back(-hf.x, +hf.y, StartUV.x,	EndUV.y); // 왼쪽 아래
	vertices_uv.emplace_back(+hf.x, +hf.y, EndUV.x,		EndUV.y); // 오른쪽 아래
	vertices_uv.emplace_back(-hf.x, +hf.y, StartUV.x,	EndUV.y); // 왼쪽 아래
	vertices_uv.emplace_back(+hf.x, -hf.y, EndUV.x,		StartUV.y); // 오른쪽 위

	VS = new VertexShader(L"Shader/VertexShader/VertexUV.hlsl",1);
	PS = new PixelShader(L"Shader/PixelShader/PixelUV.hlsl");

	VB = new VertexBuffer(vertices_uv.data(), sizeof(VertexUV), vertices_uv.size());
	CB = new ColourBuffer();
}

RectUV::~RectUV()
{
	delete VS;
	delete PS;
	delete VB;
	delete CB;
}

void RectUV::Render()
{
	CB->SetPS(0);
	VB->Set(type);
	VS->Set();
	PS->Set();
	DVC->Draw(vertices_uv.size(), 0);
}
