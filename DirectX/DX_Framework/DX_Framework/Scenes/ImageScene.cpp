#include "framework.h"
#include "ImageScene.h"

ImageScene::ImageScene()
{
	bg = new Background(L"Texture/Image/bg.png", Vector2(WIN_CENTER_X, WIN_CENTER_Y), Vector2(WIN_WIDTH, WIN_HEIGHT));

	image = new NewUV(L"Texture/Image/PvZ2.png", Vector2(WIN_CENTER_X, WIN_CENTER_Y - 100),
		Vector2(1, 1), 0.0f,
		new RectUV(Vector2(300, 300),Vector2(1,0),Vector2(0,1))
	);

	basicTriangle = new NewTriangle(
		Vector2(WIN_CENTER_X, WIN_CENTER_Y-200),	//position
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
	bg->Update();

	image->pos.x = MouseManager::Get()->GetMousePos().x;
	image->pos.y = MouseManager::Get()->GetMousePos().y;
	image->Update();

	basicTriangle->pos.x -= 2.0f;
	if(basicTriangle->pos.x <= -WIN_CENTER_X)
		basicTriangle->pos.x += WIN_WIDTH*2;
	basicTriangle->Update();
}

void ImageScene::Render()
{
	bg->Render();
	image->Render();
	basicTriangle->Render();
}
