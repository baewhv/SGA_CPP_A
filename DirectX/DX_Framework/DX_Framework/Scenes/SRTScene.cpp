#include "framework.h"

SRTScene::SRTScene()
{
	view = new MatrixBuffer();
	projection = new MatrixBuffer();

	Matrix orthographic = XMMatrixOrthographicOffCenterLH(
		0.0f, WIN_WIDTH, WIN_HEIGHT, 0.0f, -1.0f, 1.0f);


	projection->Set(orthographic);
	view->SetVS(1);
	projection->SetVS(2);

	triangle = new NewTriangle(Vector2(WIN_CENTER_X, WIN_CENTER_Y), Vector2(1, 1), 0.0f, Vector2(100, 100));
}

SRTScene::~SRTScene()
{
	delete view;
	delete projection;
	delete triangle;
}

void SRTScene::Update()
{
}

void SRTScene::Render()
{
}
