#include "framework.h"
#include "ImageScene.h"

ImageScene::ImageScene()
{
	RectUV* rUV = new RectUV(Vector2(300, 300));
	image = new NewUV(Vector2(WIN_CENTER_X, WIN_CENTER_Y - 100),
		Vector2(1, 1), 0.0f, rUV);
	ScratchImage img;
	LoadFromWICFile(L"Texture/Image/PvZ2.png", WIC_FLAGS_NONE, nullptr, img);
	CreateShaderResourceView(DEVICE, img.GetImages(), img.GetImageCount(), img.GetMetadata(), &srv);

	basicTriangle = new NewTriangle(
		Vector2(WIN_CENTER_X, WIN_CENTER_Y - 100),	//position
		Vector2(1, 1),							//scale
		0.0f,
		Vector2(100, 100));
}

ImageScene::~ImageScene()
{
	delete image;
}

void ImageScene::Update()
{
	image->pos.x = MouseManager::Get()->GetMousePos().x;
	image->pos.y = MouseManager::Get()->GetMousePos().y;
	image->Update();
	basicTriangle->Update();
}

void ImageScene::Render()
{
	DVC->PSSetShaderResources(0, 1, &srv);
	image->Render();
	basicTriangle->Render();
}
