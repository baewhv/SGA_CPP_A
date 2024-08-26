#include "framework.h"


NewUV::NewUV(Vector2 p, Vector2 s, float a, Float2 size, Float2 StartUV, Float2 EndUV, D3D11_PRIMITIVE_TOPOLOGY type)
: Transform(p, s, a)
{
	rectUV = new RectUV(size, StartUV, EndUV, type);
}

NewUV::NewUV(Vector2 p, Vector2 s, float a, RectUV* uv, D3D11_PRIMITIVE_TOPOLOGY type)
	: Transform(p, s, a)
{
	rectUV = uv;
}

NewUV::~NewUV()
{
	delete rectUV;
}

void NewUV::Update(Matrix* parent)
{
	WorldUpdate();
}

void NewUV::Render()
{
	WB->SetVS(0);
	rectUV->Render();
}
