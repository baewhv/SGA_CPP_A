#include "framework.h"


NewUV::NewUV(wstring file_loc, Vector2 p, Vector2 s, float a, Float2 size, Float2 StartUV, Float2 EndUV, D3D11_PRIMITIVE_TOPOLOGY type)
: Transform(p, s, a)
{
	rectUV = new RectUV(size, StartUV, EndUV, type);

	ScratchImage img;
	LoadFromWICFile(file_loc.c_str(), WIC_FLAGS_NONE, nullptr, img);
	CreateShaderResourceView(DEVICE, img.GetImages(), img.GetImageCount(), img.GetMetadata(), &srv);
}

NewUV::NewUV(wstring file_loc, Vector2 p, Vector2 s, float a, RectUV* uv, D3D11_PRIMITIVE_TOPOLOGY type)
	: Transform(p, s, a)
{
	rectUV = uv;
	ScratchImage img;
	LoadFromWICFile(file_loc.c_str(), WIC_FLAGS_NONE, nullptr, img);
	CreateShaderResourceView(DEVICE, img.GetImages(), img.GetImageCount(), img.GetMetadata(), &srv);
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
	DVC->PSSetShaderResources(0, 1, &srv);
	rectUV->Render();
}
