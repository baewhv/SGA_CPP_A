#include "framework.h"

bool frameCheck = false;
int frames = 0;

SRTScene::SRTScene()
{
	view = new MatrixBuffer();
	projection = new MatrixBuffer();

	Matrix orthographic = XMMatrixOrthographicOffCenterLH(
		0.0f, WIN_WIDTH, WIN_HEIGHT, 0.0f, -1.0f, 1.0f);

	projection->Set(orthographic);

	view->SetVS(1);
	projection->SetVS(2);

	{
		basicTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),							//scale
			0.0f,
			Vector2(100, 100));
		//basicTriangle->SetColor(Float4(1.0f, 0.0f, 0.0f, 1.0f));
		rotateTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 200, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),								//scale
			20.0f,										//rotation
			Vector2(100, 100));
		rotateTriangle->SetColor(Float4(0.0f, 1.0f, 0.0f, 1.0f));
		scaleTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 200, WIN_CENTER_Y - 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(200, 100));
		scaleTriangle->SetColor(Float4(0.0f, 0.0f, 1.0f, 1.0f));
		moveTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 300, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),							//scale
			0.0f,
			Vector2(100, 100));
		moveTriangle->SetColor(Float4(1.0f, 1.0f, 0.0f, 1.0f));
		spinTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X - 100, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
		spinTriangle->SetColor(Float4(0.0f, 1.0f, 1.0f, 1.0f));
		bumpTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 100, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
		bumpTriangle->SetColor(Float4(1.0f, 0.0f, 1.0f, 1.0f));
		twinkleTriangle = new NewTriangle(
			Vector2(WIN_CENTER_X + 300, WIN_CENTER_Y + 100),	//position
			Vector2(1, 1),								//scale
			0.0f,										//rotation
			Vector2(100, 100));
	}

	image = new RectUV(Vector2(300, 300));


}

SRTScene::~SRTScene()
{
	delete view;
	delete projection;
	delete basicTriangle;
	delete rotateTriangle;
	delete moveTriangle;
	delete scaleTriangle;
	delete spinTriangle;
	delete bumpTriangle;
	delete twinkleTriangle;

}

void SRTScene::Update()
{
	frames++;
	if ((frames / 30) % 2 != 0)
	{
		frameCheck = false;
	}
	else
	{
		frameCheck = true;
	}

	moveTriangle->pos.x += 1.0f * (frameCheck ? 1.0f : -1.0f);
	moveTriangle->pos.y += 1.0f * (frameCheck ? 1.0f : -1.0f);
	spinTriangle->rot.z += 0.2f * (frameCheck ? 1.0f : -1.0f);

	bumpTriangle->scale.x += 0.01f * (frameCheck ? 1.0f : -1.0f);
	bumpTriangle->scale.y += 0.01f * (frameCheck ? 1.0f : -1.0f);

	twinkleTriangle->SetColor(Float4(
		0.5f + (0.1f * (frameCheck ? 1.0f : -1.0f)), 
		0.2f + (0.1f * (frameCheck ? 1.0f : -1.0f)), 
		0.0f, 
		1.0f));


	basicTriangle->Update();
	rotateTriangle->Update();
	scaleTriangle->Update();
	moveTriangle->Update();
	spinTriangle->Update();
	bumpTriangle->Update();
	twinkleTriangle->Update();

}

void SRTScene::Render()
{
	basicTriangle->Render();
	rotateTriangle->Render();
	scaleTriangle->Render();
	moveTriangle->Render();
	spinTriangle->Render();
	bumpTriangle->Render();
	twinkleTriangle->Render();
}
